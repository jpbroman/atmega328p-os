PORT ?= /dev/ttyACM0
all:
	cmake -S . -B build -DCMAKE_C_COMPILER=avr-gcc -DCMAKE_ASM_COMPILER=avr-gcc && cmake --build build
upload: all
	avrdude -c arduino -p m328p -P $(PORT) -U flash:w:build/rtos.elf:e
