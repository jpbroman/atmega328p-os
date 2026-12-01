#pragma once
#include <stdint.h>
#include <stddef.h>
#include <setjmp.h>
typedef void (*task_fn_t)(void*);
typedef struct { task_fn_t fn; void* arg; volatile uint8_t* sp; int active; int priority; } os_task_t;
extern volatile uint8_t *os_current_sp, *os_next_sp;
void os_init(void);
int os_task_create(task_fn_t fn, void* arg, uint8_t* stack, uint32_t stack_size, int priority);
void os_start(void);
void os_yield(void);
void os_schedule(void);
