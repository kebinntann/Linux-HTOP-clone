#include <stdio.h>
#include <unistd.h>
#include "process.h"
#include "memory.h"

int main() {
    while (1) {
    	printf("Hello World\n");
    	memory();
    	process();
        sleep(3);
    }
	return 0;
}
