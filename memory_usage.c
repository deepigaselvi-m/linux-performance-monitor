#include <stdio.h>
#include "monitor.h"

void display_memory_usage(void) {

    FILE *fp;
    char buffer[256];

    unsigned long total_memory = 0;
    unsigned long available_memory = 0;
    unsigned long used_memory;

    fp = fopen("/proc/meminfo", "r");

    if (fp == NULL) {
        printf("Unable to read memory information.\n");
        return;
    }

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
        printf("Unable to get memory information.\n");
        return;
    }

    used_memory = total_memory - available_memory;

    printf("\n===== MEMORY USAGE =====\n");

    printf("Total Memory: %.2f GB\n",
           total_memory / (1024.0 * 1024.0));

    printf("Used Memory: %.2f GB\n",
           used_memory / (1024.0 * 1024.0));

    printf("Available Memory: %.2f GB\n",
           available_memory / (1024.0 * 1024.0));
}