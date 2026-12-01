#pragma once
#include <stdint.h>
typedef struct { volatile int count; } sem_t;
typedef struct { volatile int locked; int owner; } mutex_t;
void sem_init(sem_t* s, int val);
void sem_wait(sem_t* s);
void sem_post(sem_t* s);
void mutex_init(mutex_t* m);
void mutex_lock(mutex_t* m);
void mutex_unlock(mutex_t* m);
