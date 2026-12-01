#include "hal/hal.h"
int main(void){
    hal_init(); hal_serial_init(115200);
    for(;;){
        hal_serial_write('A');
        for(volatile long d=0; d<100000; d++){}
    }
    return 0;
}
