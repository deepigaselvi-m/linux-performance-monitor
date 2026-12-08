#include <stdio.h>
#include "monitor.h"

void display_system_uptime(void) {

    FILE *fp;
    double uptime_seconds;

    int days, hours, minutes, seconds;

    fp = fopen("/proc/uptime", "r");

    if (fp == NULL) {
        printf("Unable to read system uptime.\n");
        return;
    }

    if (fscanf(fp, "%lf", &uptime_seconds) != 1) {
        printf("Unable to retrieve uptime.\n");
        fclose(fp);
        return;
    }

    fclose(fp);

    seconds = (int)uptime_seconds;

    days = seconds / 86400;
    seconds %= 86400;

    hours = seconds / 3600;
    seconds %= 3600;

    minutes = seconds / 60;
    seconds %= 60;

    printf("\n===== SYSTEM UPTIME =====\n");
    printf("Uptime: %d days, %d hours, %d minutes, %d seconds\n",
           days, hours, minutes, seconds);
}