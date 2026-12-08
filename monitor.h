#ifndef MONITOR_H
#define MONITOR_H

void display_cpu_info(void);

void display_cpu_usage(void);

int read_cpu_times(unsigned long long *total,
                   unsigned long long *idle);

void display_memory_usage(void);

void display_system_uptime(void);
void display_processes(void);
void live_monitor(void);

#endif