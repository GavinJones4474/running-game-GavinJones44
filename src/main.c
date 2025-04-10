/**
 * @file main.c
 * @brief Program entry point.  Runs the running game simulation
 *
 * Course: CSC3210
 * Section: YOUR SECTION HERE
 * Assignment: Running Game
 * Name: YOUR NAME HERE
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>

#define NS_PER_SEC 1000000000

/**
 * @brief Retrieves the current system time in nano seconds
 * @return the system time in nanoseconds
 */
unsigned long gettime_ns() {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec * NS_PER_SEC + ts.tv_nsec;
}

/**
 * @brief Program entry procedure for the running game simulation
 */
int main(int arc, char* argv[]) {

    if(argc != 2) {
        printf("Usage: playground param_file\n");
        return 1;
    }
	
	return 0;
}
