# ATmega328P – RTOS och uppgift 2

Projektet innehåller en liten RTOS för ATmega328P samt ett exempel i
`examples/blink.c`.

## Uppgift 2 – LED

Den ombordens LED:n är kopplad till pinne 13 (PB5). Uppgiften gör följande:

| Tidpunkt | LED |
|---|---|
| 0–60 sekunder | av |
| 60–62 sekunder | tänd |
| 62–120 sekunder | av |
| 120–122 sekunder | tänd |

LED:n tänds alltså i **2 sekunder var 60:e sekund**. Tiden mäts med Timer0 och
en millisekundstid, inte med busy-loop-fördröjningar. Det gör att uppgiften
blir oberoende av optimeringsnivå och processorbelastning.

`task2_led()` i `examples/blink.c` är icke-blockerande. Den kontrollerar om det
är dags att tända eller slockna LED:n vid varje genomomgång i huvudloopen.

## Bygga

Verktyg som behövs:

- `avr-gcc`
- `avr-objcopy`
- `cmake` (alternativt `make`)
- `avrdude` vid flashning

Bygg med CMake:

```sh
cmake -S . -B build -DCMAKE_C_COMPILER=avr-gcc -DCMAKE_ASM_COMPILER=avr-gcc
cmake --build build
```

Eller med Make:

```sh
make
```

Firmware finns i `build/rtos.elf`.

## Testa

Logiktesterna körs med en vanlig C-kompilator och behöver ingen AVR-hårdvara:

```sh
./test.sh
```

Eller:

```sh
make test
```

Testerna verifierar task 1 vid 30 och 60 sekunder samt LED:ns tänd- och
släcktidpunkter vid 60, 62, 120 och 122 sekunder.

## Flasha

```sh
make upload PORT=/dev/ttyACM0
```

Eller direkt:

```sh
avrdude -c arduino -p m328p -P /dev/ttyACM0 -U flash:w:build/rtos.elf:e
```

## Seriell utskrift

Uppgift 1 körs först vid 30 sekunder och därefter var 30:e sekund. Varje
seriellt meddelande innehåller faktisk upptid i sekund:

```text
[0] ATmega328P ready
[30] tick 30s
[60] tick 60s
[60] LED on
[62] LED off
[90] tick 90s
[120] tick 120s
[120] LED on
[122] LED off
```

UART använder 115200 baud, 8 databitar, ingen paritet och 1 stoppbit.
