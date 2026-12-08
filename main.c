#include <stdio.h>
#include "monitor.h"

int main(void) {

    int choice;

    printf("\n=================================\n");
    printf("       LINUX SYSTEM MONITOR      \n");
    printf("=================================\n");

    printf("\n1. CPU Information\n");
    printf("2. CPU Usage\n");
    printf("3. Memory Usage\n");
    printf("4. System Uptime\n");
    printf("5. Process Monitoring\n");
    printf("6. Live Monitoring\n");
    printf("7. Exit\n");

    printf("\nEnter your choice: ");

    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    switch (choice) {

        case 1:
            display_cpu_info();
            break;

        case 2:
            display_cpu_usage();
            break;

        case 3:
            display_memory_usage();
            break;

        case 4:
            display_system_uptime();
            break;

        case 5:
            display_processes();
            break;

        case 6:
            live_monitor();
            break;

        case 7:
            printf("Exiting System Monitor.\n");
            break;

        default:
            printf("Invalid choice.\n");
    }

    return 0;
}