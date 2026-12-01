#include <avr/interrupt.h>
#include "hal.h"
#include <avr/io.h>
void hal_pin_mode(int pin, int mode){
    int p = (pin==13)?5:pin; if(mode) DDRB |= (1<<p); else DDRB &= ~(1<<p);
}
int hal_pin_read(int pin){ int p=(pin==13)?5:pin; return (PINB >> p) & 1; }
void hal_gpio_write(int pin, int val){ int p=(pin==13)?5:pin; if(val) PORTB |= (1<<p); else PORTB &= ~(1<<p); }

void hal_serial_init(int baud){
    (void)baud;
    UBRR0H = 0;
    UBRR0L = 8; /* 115200 @16MHz */
    UCSR0B = (1<<TXEN0);
    UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);
}
int hal_serial_read(void){ return -1; }
void hal_serial_write(char c){
    while(!(UCSR0A & (1<<UDRE0)));
    UDR0 = c;
}

#include <avr/eeprom.h>
uint8_t hal_eeprom_read(int addr){ return eeprom_read_byte((const uint8_t*)addr); }
void hal_eeprom_write(int addr, uint8_t val){ eeprom_write_byte((uint8_t*)addr, val); }

void hal_init(void){}
void hal_timer_init(uint32_t hz){
    (void)hz;
    TCCR1B = (1<<WGM12);
    OCR1A = 2499;
    TIMSK1 = (1<<OCIE1A);
    TCCR1B |= (1<<CS11)|(1<<CS10);
    sei();
}

ISR(TIMER0_COMPA_vect){ /* trigger context switch */ }
