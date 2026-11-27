/* SPDX-License-Identifier: MIT */
#include "sched.h"
#include "io.h"
#include "memory.h"

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#define MAX_TASKS 8u
#define TASK_STACK_SIZE 16384u

typedef struct {
    uint64_t rsp;
    void *stack;
    const char *name;
    int ready;
} Task;

static Task tasks[MAX_TASKS];
static size_t task_count;
static size_t current;

extern void context_switch(uint64_t *old_rsp, uint64_t new_rsp);

static void task_exit(void)
{
    tasks[current].ready = 0;
    for (;;) {
        sched_yield();
    }
}

void sched_init(void)
{
    task_count = 0;
    current = 0;
    for (size_t index = 0; index < MAX_TASKS; ++index) {
        tasks[index].rsp = 0;
        tasks[index].stack = NULL;
        tasks[index].name = NULL;
        tasks[index].ready = 0;
    }
    tasks[0].name = "shell";
    tasks[0].ready = 1;
    task_count = 1;
}

int sched_spawn(TaskEntry entry, const char *name)
{
    if (task_count >= MAX_TASKS || entry == NULL) {
        return -1;
    }
    void *stack = kmalloc(TASK_STACK_SIZE);
    if (stack == NULL) {
        return -1;
    }
    uint64_t top = ((uint64_t)stack + TASK_STACK_SIZE) & ~(uint64_t)15u;
    uint64_t *frame = (uint64_t *)(top - 64u);
    frame[0] = 0; /* r15 */
    frame[1] = 0; /* r14 */
    frame[2] = 0; /* r13 */
    frame[3] = 0; /* r12 */
    frame[4] = 0; /* rbx */
    frame[5] = 0; /* rbp */
    frame[6] = (uint64_t)entry;
    frame[7] = (uint64_t)task_exit;
    Task *task = &tasks[task_count];
    task->rsp = (uint64_t)frame;
    task->stack = stack;
    task->name = name;
    task->ready = 1;
    ++task_count;
    return (int)(task_count - 1);
}

void sched_yield(void)
{
    if (task_count < 2) {
        return;
    }
    size_t next = current;
    for (size_t attempt = 1; attempt < task_count; ++attempt) {
        size_t candidate = (current + attempt) % task_count;
        if (tasks[candidate].ready) {
            next = candidate;
            break;
        }
    }
    if (next == current) {
        return;
    }
    size_t previous = current;
    current = next;
    context_switch(&tasks[previous].rsp, tasks[current].rsp);
}

void sched_print(void)
{
    kprintf("tasks=%u current=%u\n", (unsigned)task_count, (unsigned)current);
    for (size_t index = 0; index < task_count; ++index) {
        kprintf("  [%u] %s %s\n", (unsigned)index,
                tasks[index].name != NULL ? tasks[index].name : "?",
                tasks[index].ready ? "ready" : "done");
    }
}

size_t sched_task_count(void)
{
    return task_count;
}
