#include "os.h"
#include "hal/hal.h"
int main(void){
    hal_init(); hal_serial_init(115200);
    hal_pin_mode(13,1);
    int n=0;
    for(;;){
        hal_gpio_write(13,1);
        for(volatile long d=0; d<300000; d++){} // ~3s
        hal_gpio_write(13,0);
        /* tick every 30s (approx) */
        if((n%30)==0){
            const char* msg="tick "; for(const char*p=msg;*p;p++) hal_serial_write(*p);
            int secs=n; char buf[12]; int i=0;
            if(secs==0) buf[i++]='0';
            int t=secs; while(t>0){ buf[i++]='0'+(t%10); t/=10; }
            while(i>0) hal_serial_write(buf[--i]);
            const char* s2="s\r\n"; for(const char*p=s2;*p;p++) hal_serial_write(*p);
        }
        n++;
        for(volatile long d=0; d<300000; d++){} // ~3s
    }
    return 0;
}
