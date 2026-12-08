#include <stdio.h>
#include <unistd.h>
#include "monitor.h"

void live_monitor(void) {

    unsigned long long total1, total2;
    unsigned long long idle1, idle2;

    unsigned long long total_difference;
    unsigned long long idle_difference;

    unsigned long total_memory;
    unsigned long available_memory;
    unsigned long used_memory;

    double cpu_usage;

    FILE *fp;

    char buffer[256];

    if (!read_cpu_times(&total1, &idle1)) {
        printf("Unable to read CPU statistics.\n");
        return;
    }

    while (1) {

        sleep(1);

        if (!read_cpu_times(&total2, &idle2)) {
            printf("Unable to read CPU statistics.\n");
            return;
        }

        total_difference = total2 - total1;
        idle_difference = idle2 - idle1;

        if (total_difference == 0) {
            cpu_usage = 0;
        } else {
            cpu_usage = 100.0 *
                (total_difference - idle_difference) / total_difference;
        }

        total1 = total2;
        idle1 = idle2;

        fp = fopen("/proc/meminfo", "r");

        if (fp == NULL) {
            printf("Unable to read memory information.\n");
            return;
        }

        total_memory = 0;
        available_memory = 0;

        while (fgets(buffer, sizeof(buffer), fp) != NULL) {

            if (sscanf(buffer, "MemTotal: %lu", &total_memory) == 1) {
                continue;
            }

            if (sscanf(buffer, "MemAvailable: %lu", &available_memory) == 1) {
                continue;
            }
        }

        fclose(fp);

        if (total_memory == 0) {
            printf("Unable to read memory values.\n");
            return;
        }

        used_memory = total_memory - available_memory;

        printf("\033[H\033[J");

        printf("========================================\n");
        printf("         LINUX SYSTEM MONITOR\n");
        printf("========================================\n");

        printf("\nCPU\n");
        printf("----------------------------------------\n");
        printf("CPU Usage: %.2f%%\n", cpu_usage);

        printf("\nMEMORY\n");
        printf("----------------------------------------\n");

        printf("Total Memory: %.2f GB\n",
               total_memory / (1024.0 * 1024.0));

        printf("Used Memory: %.2f GB\n",
               used_memory / (1024.0 * 1024.0));

        printf("Available Memory: %.2f GB\n",
               available_memory / (1024.0 * 1024.0));

        printf("\n========================================\n");
        printf("Refreshing every second...\n");
        printf("Press Ctrl+C to exit.\n");
    }
}