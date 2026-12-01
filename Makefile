PORT ?= /dev/ttyACM0
CC ?= cc

all:
	cmake -S . -B build -DCMAKE_C_COMPILER=avr-gcc -DCMAKE_ASM_COMPILER=avr-gcc && cmake --build build

test:
	CC="$(CC)" ./test.sh

upload: all
	avrdude -c arduino -p m328p -P $(PORT) -U flash:w:build/rtos.elf:e
