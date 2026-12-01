#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define main blink_example_main
#include "../examples/blink.c"
#undef main

static char serial_output[256];
static int serial_length = 0;
static int led_state = -1;

void hal_init(void) {}
void hal_timer_init(uint32_t hz) { (void)hz; }
void hal_millis_init(void) {}
uint32_t hal_millis(void) { return 0; }
void hal_gpio_write(int pin, int val) { assert(pin == LED_PIN); led_state = val; }
int hal_pin_read(int pin) { (void)pin; return 0; }
void hal_pin_mode(int pin, int mode) { assert(pin == LED_PIN); assert(mode == 1); }
void hal_serial_init(uint32_t baud) { assert(baud == 115200); }
int hal_serial_read(void) { return -1; }
void hal_serial_write(char c) { serial_output[serial_length++] = c; }
uint8_t hal_eeprom_read(int addr) { (void)addr; return 0; }
void hal_eeprom_write(int addr, uint8_t val) { (void)addr; (void)val; }

static void assert_serial(const char *expected){
    serial_output[serial_length] = '\0';
    assert(strcmp(serial_output, expected) == 0);
}

int main(void){
    task1_tick(0);
    task1_tick(29999);
    assert(serial_length == 0);

    task1_tick(30000);
    assert_serial("[30] tick 30s\r\n");

    task1_tick(59999);
    assert_serial("[30] tick 30s\r\n");

    task1_tick(60000);
    assert_serial("[30] tick 30s\r\n[60] tick 60s\r\n");

    task2_led(0);
    task2_led(59999);
    assert(led_state == -1);

    task2_led(60000);
    assert(led_state == 1);
    assert_serial("[30] tick 30s\r\n[60] tick 60s\r\n[60] LED on\r\n");

    task2_led(61999);
    assert(led_state == 1);

    task2_led(62000);
    assert(led_state == 0);
    assert_serial("[30] tick 30s\r\n[60] tick 60s\r\n[60] LED on\r\n[62] LED off\r\n");

    task2_led(119999);
    assert(led_state == 0);

    task2_led(120000);
    assert(led_state == 1);
    assert_serial("[30] tick 30s\r\n[60] tick 60s\r\n[60] LED on\r\n[62] LED off\r\n[120] LED on\r\n");

    task2_led(122000);
    assert(led_state == 0);
    assert_serial("[30] tick 30s\r\n[60] tick 60s\r\n[60] LED on\r\n[62] LED off\r\n[120] LED on\r\n[122] LED off\r\n");

    puts("task1_tick and task2_led: OK");
    return 0;
}
