all:
	cmake -S . -B build && cmake --build build
upload:
	avrdude -c arduino -p m328p -P /dev/ttyUSB0 -U flash:w:build/rtos.elf:e
