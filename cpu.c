#include <stdio.h>
#include <string.h>

void display_cpu_info(){
    FILE *fp;
    char buffer[1024];

    int cpu_count =0,cpu;
    char model[256] = "Unknown";

    fp = fopen("/proc/cpuinfo","r");

    if(fp == NULL){
        printf("Unable to read CPU information.\n");
        return;
    }

    while(fgets(buffer,sizeof(buffer),fp)!=NULL) {
        if (strstr(buffer, "processor") != NULL) {
            cpu_count++;
        }

        if (strstr(buffer, "model name") != NULL) {
            sscanf(buffer, "model name : %[^\n]", model);
        }
    }
    printf("CPU model: %s\n",model);
    printf("Logical processor count: %d\n",cpu_count);
    fclose(fp);
}

int main(){
    display_cpu_info();
    return 0;
}