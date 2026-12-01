#include "hal.h"
#include <avr/io.h>
void hal_pin_mode(int pin, int mode){
    if(mode) DDRB |= (1<<pin); else DDRB &= ~(1<<pin);
}
int hal_pin_read(int pin){ return (PINB >> pin) & 1; }
void hal_gpio_write(int pin, int val){ if(val) PORTB |= (1<<pin); else PORTB &= ~(1<<pin); }

void hal_serial_init(int baud){ (void)baud; }
int hal_serial_read(void){ return -1; }
void hal_serial_write(char c){ (void)c; }

#include <avr/eeprom.h>
uint8_t hal_eeprom_read(int addr){ return eeprom_read_byte((const uint8_t*)addr); }
void hal_eeprom_write(int addr, uint8_t val){ eeprom_write_byte((uint8_t*)addr, val); }

void hal_init(void){}
void hal_timer_init(uint32_t hz){ (void)hz; }
