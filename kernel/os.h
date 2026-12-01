#pragma once
#include <stdint.h>
#include <stddef.h>
#include <setjmp.h>
typedef void (*task_fn_t)(void*);
typedef struct { task_fn_t fn; void* arg; jmp_buf ctx; int active; int priority; } os_task_t;
void os_init(void);
int os_task_create(task_fn_t fn, void* arg, uint8_t* stack, uint32_t stack_size, int priority);
void os_start(void);
void os_yield(void);
