#include "os.h"
#include "hal/hal.h"
#define MAX_TASKS 8
#define MAX_PRIO 4
static struct { task_fn_t fn; void* arg; uint8_t* sp; int active; int priority; uint32_t slice; } tasks[MAX_TASKS];
static int current = -1;
static int ntasks = 0;

int os_task_create(task_fn_t fn, void* arg, uint8_t* stack, uint32_t stack_size, int priority) {
    if (ntasks >= MAX_TASKS) return -1;
    tasks[ntasks].fn = fn;
    tasks[ntasks].arg = arg;
    tasks[ntasks].sp = stack + stack_size;
    tasks[ntasks].active = 1;
    tasks[ntasks].priority = priority < 0 ? 0 : (priority >= MAX_PRIO ? MAX_PRIO-1 : priority);
    tasks[ntasks].slice = 0;
    return ntasks++;
}

static int pick_next(void) {
    int best = -1;
    for (int i = 0; i < ntasks; i++) {
        if (!tasks[i].active) continue;
        if (best == -1 || tasks[i].priority > tasks[best].priority ||
            (tasks[i].priority == tasks[best].priority && tasks[i].slice < tasks[best].slice)) {
            best = i;
        }
    }
    return best;
}

void os_start(void) {
    hal_timer_init(1000);
    current = pick_next();
    tasks[current].fn(tasks[current].arg);
}

void os_yield(void) {
    if (current >= 0) tasks[current].slice++;
    int next = pick_next();
    if (next != current) current = next;
}
