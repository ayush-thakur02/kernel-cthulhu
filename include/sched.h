/* SPDX-License-Identifier: MIT */
#ifndef KERNEL_CTHULHU_SCHED_H
#define KERNEL_CTHULHU_SCHED_H

#include <stddef.h>

typedef void (*TaskEntry)(void);

void sched_init(void);
int sched_spawn(TaskEntry entry, const char *name);
void sched_yield(void);
void sched_print(void);
size_t sched_task_count(void);

#endif /* KERNEL_CTHULHU_SCHED_H */
