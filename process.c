#include <stdio.h>
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <pwd.h>
#include <sys/types.h>
#include "process.h"

char *get_command(long pid) {
	//Isolated PID Path String
	char filepath[256];
	snprintf(filepath, sizeof(filepath),"/proc/%ld/cmdline", pid);

	//Open PID Status
	FILE *fp = fopen(filepath, "r");

	//Error Handling
	if (fp == NULL) {
		perror("fopen");
		return NULL;
	}

	//Extract User
	char buffer[256];
	static char command[256];

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
	    snprintf(command, sizeof(command), "%s", buffer);

		fclose(fp);
		return command;
	}

	fclose(fp);

	return "";
}

char *get_user(long pid) {
	//Isolated PID Path String
	char filepath[256];
	snprintf(filepath, sizeof(filepath),"/proc/%ld/status", pid);

	//Open PID Status
	FILE *fp = fopen(filepath, "r");

	//Error Handling
	if (fp == NULL) {
		perror("fopen");
		return NULL;
	}

	//Extract User
	char buffer[256];
	unsigned int uid = 0;
	int found = 0;

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		if (strncmp(buffer, "Uid:", 4) == 0) {
			char *value = strchr(buffer, ':');

			if (value != NULL) {
				char *end;

				strtoul(value + 1, &end, 10);

				uid = (unsigned int)strtoul(end, NULL, 10);

				found = 1;
				break;
			}
		}
	}

	fclose(fp);

	if (!found) {
		return NULL;
	}

	//Convert UID to Name
	struct passwd *user = getpwuid(uid);

	if (user == NULL) {
		return NULL;
	}

	return user->pw_name;
}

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
    printf("%-10s %-15s %8s %12s %-20s\n", "PID", "USER", "CPU%", "MEMORY", "COMMAND");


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

		if (pid != 0) {
			double memory = 0;
			char *user;
			char *command;

			if (*end == '\0' && end != entry->d_name) {
				//Function to extrapolate user and memory
				memory = get_memory(pid);
				user = get_user(pid);
				command = get_command(pid);
			}

			printf("%-10ld %-15s %8.1f %9.2f MB %-20s\n", pid, user, 0.0, memory, command);
		}
	}
	closedir(proc);
}
