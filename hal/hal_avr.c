#include "hal.h"
#include <avr/io.h>
void hal_pin_mode(int pin, int mode){
    if(mode) DDRB |= (1<<pin); else DDRB &= ~(1<<pin);
}
int hal_pin_read(int pin){ return (PINB >> pin) & 1; }
void hal_gpio_write(int pin, int val){ if(val) PORTB |= (1<<pin); else PORTB &= ~(1<<pin); }
