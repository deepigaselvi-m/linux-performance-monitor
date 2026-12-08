#include <stdio.h>
#include <string.h>
#include "monitor.h"

void display_cpu_info(void) {
    FILE *fp;
    char buffer[1024];
    char model[256] = "Unknown";
    int cpu_count = 0;

    fp = fopen("/proc/cpuinfo", "r");

    if (fp == NULL) {
        printf("Unable to read CPU information.\n");
        return;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {

        if (strstr(buffer, "processor") != NULL) {
            cpu_count++;
        }

        if (strstr(buffer, "model name") != NULL) {
            sscanf(buffer, "model name : %255[^\n]", model);
        }
    }

    printf("\n===== CPU INFORMATION =====\n");
    printf("CPU Model: %s\n", model);
    printf("Logical Processors: %d\n", cpu_count);

    fclose(fp);
}