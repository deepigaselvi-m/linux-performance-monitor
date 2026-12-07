#include <stdio.h>

int main() {
    FILE *fp;
    char buffer[256];
    long total_memory;

    fp = fopen("/proc/meminfo", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    fgets(buffer, sizeof(buffer), fp);

    sscanf(buffer, "MemTotal: %ld", &total_memory);

    printf("Total Memory: %.2f GB\n",
           total_memory / (1024.0 * 1024.0));

    fclose(fp);

    return 0;
}
