#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include "process.h"

double get_memory(long pid) {
	//Isolated PID Path String
	char filepath[256];
	snprintf(filepath, sizeof(filepath),"/proc/%ld/status", pid);

	//Open PID Status
	FILE *fp = fopen(filepath, "r");

	//Error Handling
	if (fp == NULL) {
		perror("fopen");
		return 1;
	}

	//Extract Memory
	char buffer[256];

	long memory = 0;
	double memory_mb = 0;

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
    		if (strstr(buffer, "VmRSS:") == buffer) {
        		char *value = strchr(buffer, ':');

        		if (value != NULL) {
           			 memory = strtol(value + 1, NULL, 10);
				 memory_mb = memory / 1024.0;
           			 break;
        		}
    		}
	}

	fclose(fp);
	return memory_mb;
}

void process(){
	printf("%-10s %-15s %10s\n", "PID", "USER", "MEMORY");


	DIR *proc = opendir("/proc/");

	//Error Handling
	if (proc == NULL) {
		perror("opendir");
		return;
	}

	// Loop
	struct dirent *entry;

	while ((entry = readdir(proc)) != NULL) {
    		
		char *end;
		long pid = strtol(entry->d_name, &end, 10);
		
		double memory = 0;
		if (*end == '\0' && end != entry->d_name) {
			//Function to extrapolate user and memory
			memory = get_memory(pid);
		}
		
		if (pid != 0){
			printf("%-10ld %-15s %10.2f MB\n", pid, "root", memory);
		}
	}

	closedir(proc);

}
