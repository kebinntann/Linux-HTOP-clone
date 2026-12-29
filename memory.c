#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include "memory.h"

void memory(void) {
    char buffer[256];
    FILE *fp = fopen("/proc/meminfo", "r");

    if (fp == NULL) {
        perror("fopen");
        return;
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {

        if (strstr(buffer, "MemTotal:") == buffer) {
            char *value = strchr(buffer, ':');

            if (value != NULL) {
                long total = strtol(value + 1, NULL, 10);
                printf("Total memory: %ld kB\n", total);
            }
        }

        if (strstr(buffer, "MemAvailable:") == buffer) {
            char *value = strchr(buffer, ':');

            if (value != NULL) {
                long available = strtol(value + 1, NULL, 10);
                printf("Available memory: %ld kB\n", available);
            }
        }
    }

    fclose(fp);
}
