#include "hal/hal.h"
int main(void){
    hal_init(); hal_serial_init(115200);
    hal_pin_mode(13,1);
    int ticks=0;
    int led_on=0, led_start=0;
    for(;;){
        if(!led_on && ticks%60==0 && ticks>0){
            hal_gpio_write(13,1);
            led_on=1; led_start=ticks;
            const char* on="LED on\r\n"; for(const char*p=on;*p;p++) hal_serial_write(*p);
        }
        if(led_on && (ticks-led_start)>=40){
            hal_gpio_write(13,0);
            led_on=0;
            const char* off="LED off\r\n"; for(const char*p=off;*p;p++) hal_serial_write(*p);
        }
        ticks++;
        for(volatile long d=0; d<50000; d++){}
    }
    return 0;
}
