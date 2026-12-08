#include <stdio.h>
#include "monitor.h"

int read_cpu_times(unsigned long long *total,
                   unsigned long long *idle) {

    FILE *fp;
    char buffer[256];

    unsigned long long user, nice, system, idle_time;
    unsigned long long iowait, irq, softirq, steal;

    fp = fopen("/proc/stat", "r");

    if (fp == NULL) {
        printf("Unable to read CPU statistics.\n");
        return 0;
    }

    if (fgets(buffer, sizeof(buffer), fp) == NULL) {
        fclose(fp);
        return 0;
    }

    fclose(fp);

    int values_read = sscanf(
        buffer,
        "cpu %llu %llu %llu %llu %llu %llu %llu %llu",
        &user, &nice, &system, &idle_time,
        &iowait, &irq, &softirq, &steal
    );

    if (values_read < 4) {
        return 0;
    }

    *idle = idle_time + iowait;

    *total = user + nice + system + idle_time
           + iowait + irq + softirq + steal;

    return 1;
}