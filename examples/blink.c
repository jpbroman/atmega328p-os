#include "hal/hal.h"

#define LED_PIN             13
#define TICK_INTERVAL_MS    30000UL
#define LED_INTERVAL_MS     60000UL
#define LED_ON_TIME_MS      2000UL

static void serial_print(const char *text){
    while(*text != '\0'){
        hal_serial_write(*text++);
    }
}

static void serial_print_number(uint32_t value){
    char buffer[11];
    int length = 0;

    do{
        buffer[length++] = (char)('0' + value % 10);
        value /= 10;
    }while(value != 0);

    while(length > 0){
        hal_serial_write(buffer[--length]);
    }
}

/* Uppgift 1: skriv en tick var 30:e sekund. */
static void task1_tick(uint32_t now){
    static uint32_t next_tick = TICK_INTERVAL_MS;

    if((int32_t)(now - next_tick) >= 0){
        uint32_t tick_time = next_tick;
        next_tick += TICK_INTERVAL_MS;
        serial_print("tick ");
        serial_print_number(tick_time / 1000UL);
        serial_print("s\r\n");
    }
}

/* Uppgift 2: tänd LED:i 2 sekunder en gång per minut. */
static void task2_led(uint32_t now){
    static uint32_t next_led = LED_INTERVAL_MS;
    static uint32_t led_off_at = 0;
    static uint8_t led_on = 0;

    if(!led_on && (int32_t)(now - next_led) >= 0){
        hal_gpio_write(LED_PIN, 1);
        led_on = 1;
        led_off_at = now + LED_ON_TIME_MS;
        next_led += LED_INTERVAL_MS;
        serial_print("LED on\r\n");
    }

    if(led_on && (int32_t)(now - led_off_at) >= 0){
        hal_gpio_write(LED_PIN, 0);
        led_on = 0;
        serial_print("LED off\r\n");
    }
}

int main(void){
    hal_init();
    hal_serial_init(115200);
    hal_pin_mode(LED_PIN, 1);
    hal_millis_init();
    serial_print("ATmega328P ready\r\n");

    for(;;){
        uint32_t now = hal_millis();
        task1_tick(now);
        task2_led(now);
    }
}
