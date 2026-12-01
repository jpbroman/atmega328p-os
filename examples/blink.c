#include "os.h"
#include "hal/hal.h"
static void task_tick(void* arg){
    int n=0;
    for(;;){
        int secs = n*30;
        const char* msg = "tick ";
        for(const char*p=msg; *p; p++) hal_serial_write(*p);
        /* print secs */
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
int main(void){
    hal_init(); hal_serial_init(115200);
    static uint8_t s[512];
    os_task_create(task_tick,NULL,s,sizeof(s),1);
    os_start();
    return 0;
}
