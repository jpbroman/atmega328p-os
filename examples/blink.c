#include "hal/hal.h"
int main(void){
    hal_init(); hal_serial_init(115200);
    int ticks=0;
    for(;;){
        if(ticks%30==0){
            const char* msg="tick "; for(const char*p=msg;*p;p++) hal_serial_write(*p);
            int t=ticks; char buf[12]; int i=0;
            if(t==0) buf[i++]='0';
            while(t>0){ buf[i++]='0'+(t%10); t/=10; }
            while(i>0) hal_serial_write(buf[--i]);
            const char* s2="s\r\n"; for(const char*p=s2;*p;p++) hal_serial_write(*p);
        }
        ticks++;
        for(volatile long d=0; d<100000; d++){}
    }
    return 0;
}
