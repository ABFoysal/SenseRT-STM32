#include <stdio.h>
#include <assert.h>
#include "monitor.h"
int main(void){
    Average a={0};
    for(unsigned x=0;x<4096;x++){
        for(int k=0;k<9;k++)assert(add_sample(&a,x)==-1);
        assert(add_sample(&a,x)==(int)(x*3300.0/4095.0+0.5));
    }
    for(unsigned k=0;k<9;k++)assert(add_sample(&a,k%2?4095:0)==-1);
    assert(add_sample(&a,4095)==1650);
    for(unsigned mask=0;mask<8;mask++){
        uint32_t last[]={UINT32_MAX-10,UINT32_MAX,UINT32_MAX};
        uint32_t now[]={last[0]+(mask&1?22:25),last[1]+(mask&2?1:3),last[2]+(mask&4?0:2)};
        assert(rate_fault(last,now)==mask);
        assert(rate_fault(last,now)==7);
    }
    puts("PASS 4096 ADC levels, mixed window, counter rollover and all health masks");
}
