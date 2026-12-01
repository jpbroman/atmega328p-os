#include "os.h"
#include "hal/hal.h"
static void task_tick(void* arg){
    int n=0;
    for(;;){
        int secs = n*30;
        const char* msg = "tick ";
        for(const char*p=msg; *p; p++) hal_serial_write(*p);
        char buf[12]; int i=0;
        if(secs==0) buf[i++]='0';
        int t=secs;
        while(t>0){ buf[i++]='0'+(t%10); t/=10; }
        while(i>0) hal_serial_write(buf[--i]);
        const char* s2="s\r\n";
        for(const char*p=s2; *p; p++) hal_serial_write(*p);
        n++;
        for(volatile long d=0; d<500000; d++){}
        os_yield();
    }
}
static void task_led(void* arg){
    hal_pin_mode(13,1);
    for(;;){
        hal_gpio_write(13,1);
        for(volatile long d=0; d<100000; d++){}
        hal_gpio_write(13,0);
        for(volatile long d=0; d<100000; d++){}
        os_yield();
    }
}
int main(void){
    hal_init(); hal_serial_init(115200);
    static uint8_t s1[512], s2[512];
    os_task_create(task_tick,NULL,s1,sizeof(s1),1);
    os_task_create(task_led,NULL,s2,sizeof(s2),2);
    os_start();
    return 0;
}
