PORT ?= /dev/ttyACM0
all:
	cmake -S . -B build && cmake --build build
upload: all
	avrdude -c arduino -p m328p -P $(PORT) -U flash:w:build/rtos.elf:e
