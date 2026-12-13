#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "reg.h"
#define KEY REG(0x40003000)
static QueueHandle_t raw,filtered;
static SemaphoreHandle_t serial;
static volatile unsigned progress[3],fault;
static void halt(void){
    __asm volatile("cpsid i");
    for(;;){}
}
void vApplicationStackOverflowHook(TaskHandle_t t,char *s){(void)t;(void)s;halt();}
void vApplicationMallocFailedHook(void){halt();}
static void logline(const char *s){
    if(xSemaphoreTake(serial,10)){
        if(!uart_tx(s))fault=1;
        xSemaphoreGive(serial);
    }else fault=1;
}
static void sample(void *arg){
    (void)arg;
    TickType_t start=xTaskGetTickCount();
    for(;;){
        int x=adc_sample();
        if(x<0||!xQueueSend(raw,&x,0))fault=1;
        else progress[0]++;
        if(!xTaskDelayUntil(&start,10))fault=1;
    }
}
static void process(void *arg){
    (void)arg;
    int x,sum=0,n=0;
    for(;;){
        if(!xQueueReceive(raw,&x,25)){fault=1;continue;}
        sum+=x;
        if(++n==10){
            int mv=(sum*3300+20475)/40950;
            if(!xQueueSend(filtered,&mv,0))fault=1;
            else progress[1]++;
            n=sum=0;
        }
    }
}
static void report(void *arg){
    (void)arg;
    int mv;
    for(;;){
        if(!xQueueReceive(filtered,&mv,180)){fault=1;continue;}
        char line[]="PA4,0000,mV\r\n";
        for(int i=7;i>=4;i--){line[i]='0'+mv%10;mv/=10;}
        logline(line);progress[2]++;
    }
}
static void supervisor(void *arg){
    (void)arg;
    unsigned last[3]={0};
    for(;;){
        vTaskDelay(250);
        for(int i=0;i<3;i++){
            unsigned now=progress[i];
            if(now==last[i])fault=1;
            last[i]=now;
        }
        if(fault){logline("FAULT\r\n");halt();}
        KEY=0xaaaa;
    }
}
int main(void){
    io_init();
    uart_tx((REG(RCC+36)&(1u<<29))?"WATCHDOG\r\n":"BOOT\r\n");
    REG(RCC+36)|=1<<24;
    KEY=0xcccc;KEY=0x5555;
    REG(0x40003004)=4;REG(0x40003008)=1249;
    while(REG(0x4000300c)&3){}
    KEY=0xaaaa;
    if(!adc_init())halt();
    raw=xQueueCreate(8,sizeof(int));filtered=xQueueCreate(4,sizeof(int));
    serial=xSemaphoreCreateMutex();
    if(!raw||!filtered||!serial)halt();
    if(xTaskCreate(sample,"ADC",256,0,4,0)!=pdPASS||
       xTaskCreate(process,"Mean",256,0,3,0)!=pdPASS||
       xTaskCreate(report,"UART",256,0,1,0)!=pdPASS||
       xTaskCreate(supervisor,"Health",256,0,2,0)!=pdPASS)halt();
    vTaskStartScheduler();
    halt();
}
