#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>
#include "monitor.h"

void display_processes(void) {

    DIR *directory;
    struct dirent *entry;

    char path[256];
    char buffer[256];

    FILE *fp;

    int pid;
    int count = 0;

    char process_name[100];
    unsigned long memory;

    directory = opendir("/proc");

    if (directory == NULL) {
        printf("Unable to access processes.\n");
        return;
    }

    printf("\n===== RUNNING PROCESSES =====\n");
    printf("%-10s %-25s %-15s\n", "PID", "PROCESS NAME", "MEMORY (MB)");

    while ((entry = readdir(directory)) != NULL) {

        if (!isdigit((unsigned char)entry->d_name[0])) {
            continue;
        }

        pid = atoi(entry->d_name);

        snprintf(path, sizeof(path), "/proc/%d/status", pid);

        fp = fopen(path, "r");

        if (fp == NULL) {
            continue;
        }

        strcpy(process_name, "Unknown");
        memory = 0;

        while (fgets(buffer, sizeof(buffer), fp) != NULL) {

            if (sscanf(buffer, "Name: %99[^\n]", process_name) == 1) {
                continue;
            }

            if (sscanf(buffer, "VmRSS: %lu", &memory) == 1) {
                continue;
            }
        }

        fclose(fp);

        printf("%-10d %-25s %-15.2f\n",
               pid, process_name, memory / 1024.0);

        count++;

        if (count >= 20) {
            break;
        }
    }

    closedir(directory);

    printf("\nShowing up to 20 processes.\n");
}