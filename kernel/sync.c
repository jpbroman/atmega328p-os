#include "sync.h"
#include "os.h"
void sem_init(sem_t* s, int val){ s->count=val; }
void sem_wait(sem_t* s){ while(s->count<=0) os_yield(); s->count--; }
void sem_post(sem_t* s){ s->count++; }
void mutex_init(mutex_t* m){ m->locked=0; m->owner=-1; }
void mutex_lock(mutex_t* m){ while(m->locked) os_yield(); m->locked=1; }
void mutex_unlock(mutex_t* m){ m->locked=0; }
