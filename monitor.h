#ifndef MONITOR_H
#define MONITOR_H

void display_cpu_info(void);

void display_cpu_usage(void);

int read_cpu_times(unsigned long long *total,
                   unsigned long long *idle);

void display_memory_usage(void);

#endif