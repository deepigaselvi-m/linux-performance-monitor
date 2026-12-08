#include <stdio.h>
#include <unistd.h>

void display_cpu_usage() {
    FILE *fp;
    unsigned long long user, nice, system, idle;
    unsigned long long user2, nice2, system2, idle2;
    unsigned long long total1, total2;
    unsigned long long idle_1, idle_2;
    unsigned long long total_difference, idle_difference;
    double cpu_usage;

    // First reading
    fp = fopen("/proc/stat", "r");

    if (fp == NULL) {
        printf("Unable to read CPU statistics.\n");
        return;
    }

    fscanf(fp, "cpu %llu %llu %llu %llu",
           &user, &nice, &system, &idle);

    fclose(fp);

    total1 = user + nice + system + idle;
    idle_1 = idle;

    // Wait one second
    sleep(1);

    // Second reading
    fp = fopen("/proc/stat", "r");

    if (fp == NULL) {
        printf("Unable to read CPU statistics.\n");
        return;
    }

    fscanf(fp, "cpu %llu %llu %llu %llu",
           &user2, &nice2, &system2, &idle2);

    fclose(fp);

    total2 = user2 + nice2 + system2 + idle2;
    idle_2 = idle2;

    total_difference = total2 - total1;
    idle_difference = idle_2 - idle_1;

    if (total_difference == 0) {
        printf("Unable to calculate CPU usage.\n");
        return;
    }

    cpu_usage = ((double)(total_difference - idle_difference)
                 / total_difference) * 100.0;

    printf("CPU Usage: %.2f%%\n", cpu_usage);
}

int main(){
    display_cpu_usage();
    return 0;
}