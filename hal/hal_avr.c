#include <avr/interrupt.h>
#include "hal.h"
#include <avr/io.h>
void hal_pin_mode(int pin, int mode){
    int p = (pin==13)?5:pin; if(mode) DDRB |= (1<<p); else DDRB &= ~(1<<p);
}
int hal_pin_read(int pin){ int p=(pin==13)?5:pin; return (PINB >> p) & 1; }
void hal_gpio_write(int pin, int val){ int p=(pin==13)?5:pin; if(val) PORTB |= (1<<p); else PORTB &= ~(1<<p); }

void hal_serial_init(uint32_t baud){
    if(baud == 0) return;

    uint32_t divisor = 16UL * baud;
    uint16_t ubrr = (uint16_t)((F_CPU + divisor / 2) / divisor - 1);
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;
    UBRR0H=0; UBRR0L=103; /* 9600 */
    UCSR0B = (1<<TXEN0)|(1<<RXEN0);
    UCSR0C = (1<<UCSZ01)|(1<<UCSZ00);
}
int hal_serial_read(void){ while(!(UCSR0A & (1<<RXC0))); return UDR0; }
void hal_serial_write(char c){
    while(!(UCSR0A & (1<<UDRE0)));
    UDR0 = c;
}

#include <avr/eeprom.h>
uint8_t hal_eeprom_read(int addr){ return eeprom_read_byte((const uint8_t*)addr); }
void hal_eeprom_write(int addr, uint8_t val){ eeprom_write_byte((uint8_t*)addr, val); }

void hal_init(void){}

static volatile uint32_t millis_ticks = 0;

/* Timer0: 16 MHz / 64 / 250 = 1000 Hz, alltså 1 millisekund per avbrott. */
void hal_millis_init(void){
    TCCR0A = (1<<WGM01);
    TCCR0B = (1<<CS01)|(1<<CS00);
    OCR0A = 249;
    TCNT0 = 0;
    TIMSK0 = (1<<OCIE0A);
    sei();
}

uint32_t hal_millis(void){
    uint8_t interrupts = SREG;
    cli();
    uint32_t value = millis_ticks;
    SREG = interrupts;
    return value;
}

void hal_timer_init(uint32_t hz){
    if(hz == 0) return;

    /* Välj den minsta fördelare som får plats i Timer1:s 16-bitars räknare. */
    uint32_t top = F_CPU / hz - 1;
    uint8_t prescaler_bits;
    uint16_t prescaler;
    if(top <= UINT16_MAX){
        prescaler = 1; prescaler_bits = (1<<CS10);
    }else if((top /= 8) <= UINT16_MAX){
        prescaler = 8; prescaler_bits = (1<<CS11);
    }else if((top /= 8) <= UINT16_MAX){
        prescaler = 64; prescaler_bits = (1<<CS11)|(1<<CS10);
    }else if((top /= 4) <= UINT16_MAX){
        prescaler = 256; prescaler_bits = (1<<CS12);
    }else{
        prescaler = 1024; prescaler_bits = (1<<CS12)|(1<<CS10);
    }

    OCR1A = (uint16_t)(F_CPU / (hz * prescaler) - 1);
    TCNT1 = 0;
    TCCR1A = 0;
    TCCR1B = (1<<WGM12) | prescaler_bits;
    TIMSK1 = (1<<OCIE1A);
    sei();
}

ISR(TIMER0_COMPA_vect){
    millis_ticks++;
}
