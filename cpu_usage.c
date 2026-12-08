#include <stdio.h>
#include <unistd.h>
#include "monitor.h"

void display_cpu_usage(void) {

    unsigned long long total1, total2;
    unsigned long long idle1, idle2;

    unsigned long long total_difference;
    unsigned long long idle_difference;

    double cpu_usage;

    if (!read_cpu_times(&total1, &idle1)) {
        printf("Unable to get first CPU reading.\n");
        return;
    }

    sleep(1);

    if (!read_cpu_times(&total2, &idle2)) {
        printf("Unable to get second CPU reading.\n");
        return;
    }

    total_difference = total2 - total1;
    idle_difference = idle2 - idle1;

    if (total_difference == 0) {
        printf("Unable to calculate CPU usage.\n");
        return;
    }

    cpu_usage = 100.0 *
        (total_difference - idle_difference) / total_difference;

    printf("\n===== CPU USAGE =====\n");
    printf("CPU Usage: %.2f%%\n", cpu_usage);
}