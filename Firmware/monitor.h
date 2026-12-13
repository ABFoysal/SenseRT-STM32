#pragma once
#include <stdint.h>

typedef struct {uint32_t sum,count;} Average;
static inline int add_sample(Average *a,unsigned adc){
    a->sum+=adc;
    if(++a->count<10)return -1;
    int mv=(a->sum*3300u+20475u)/40950u;
    a->sum=a->count=0;
    return mv;
}

enum {SAMPLE_SLOW=1,PROCESS_SLOW=2,UART_SLOW=4};
static inline unsigned rate_fault(uint32_t last[3],const uint32_t now[3]){
    // Nominal increments per 250 ms: 25 samples, 2 or 3 completed windows.
    const uint32_t minimum[]={23,2,2};
    unsigned bad=0;
    for(unsigned i=0;i<3;i++){
        if(now[i]-last[i]<minimum[i])bad|=1u<<i;
        last[i]=now[i];
    }
    return bad;
}
