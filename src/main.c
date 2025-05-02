/**
 * @file main.c
 * @brief Program entry point.  Runs the running game simulation
 *
 * Course: CSC3210
 * Section: 003
 * Assignment: Running Game
 * Name: Gavin Jones
 */

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>

#define NS_PER_SEC 1000000000
#define RIGHT_TO_LEFT 0
#define LEFT_TO_RIGHT 1

int current_running_count = 0;

bool running = false;
bool safe_to_run_left = false;
bool safe_to_run_right = false;

pthread_mutex_t mutex;
pthread_cond_t cond;

unsigned long gettime_ns(void);

unsigned long wait_until_safe_to_run(int direction) {
    unsigned long start_time = gettime_ns();

    pthread_mutex_lock(&mutex);
    while ((direction == LEFT_TO_RIGHT && !safe_to_run_left) ||
        (direction == RIGHT_TO_LEFT && !safe_to_run_right)) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    unsigned long end_time = gettime_ns();
    return end_time - start_time;
}

void signal_enter_field(int direction) {
    pthread_mutex_lock(&mutex);
    current_running_count++;
    printf("Child entered the field. Direction: %d, Running Count: %d\n", direction, current_running_count);
    pthread_mutex_unlock(&mutex);
}

void signal_exit_field(int direction) {
    pthread_mutex_lock(&mutex);
    current_running_count--;
    printf("Child reached the other side. Direction: %d, Running Count: %d\n", direction, current_running_count);
    pthread_mutex_unlock(&mutex);
}

void* child_thread(void* args) {
    int* numbers = (int*)args;
    int time_to_cross = numbers[0];
    int sleep_time = numbers[1];
    int crossing_count = numbers[2];
    int direction = numbers[3];

    unsigned long total_wait_time;

    // Keep traveling until the child has finished all needed crossings
    while(crossing_count > 0) {
        // Wait for the teacher to indicate that it's safe to run across
        //   - The safe direction is the direction the child needs to go
        total_wait_time += wait_until_safe_to_run(direction);

        // Tell the teacher that a child has started running across the field
        signal_enter_field(direction);

        // Run across the field
        usleep(time_to_cross);

        // Tell the teacher that the child has left the field
        signal_exit_field(direction);

        // Reduce the crossing count, wait, and try to run in the other direction
        crossing_count--;
        if(crossing_count > 0) {
            usleep(sleep_time);
            if(direction == RIGHT_TO_LEFT) {
                direction = LEFT_TO_RIGHT;
            } else {
                direction = RIGHT_TO_LEFT;
            }
        }
    }

    return NULL;
}

void signal_safe_to_run(int direction) {
    pthread_mutex_lock(&mutex);
    if (direction == LEFT_TO_RIGHT) {
        safe_to_run_left = true;
        safe_to_run_right = false;
    } else {
        safe_to_run_left = false;
        safe_to_run_right = true;
    }
    printf("Teacher: Safe to run direction %d\n", direction);
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mutex);
}

void signal_unsafe_to_run() {
    pthread_mutex_lock(&mutex);
    safe_to_run_left = false;
    safe_to_run_right = false;
    printf("Teacher: Unsafe to run\n");
    pthread_mutex_unlock(&mutex);
}

void wait_until_field_cleared() {
    pthread_mutex_lock(&mutex);
    while(current_running_count > 0) {
        pthread_cond_wait(&cond, &mutex);
    }
    printf("Teacher: Field Cleared\n");
    pthread_mutex_unlock(&mutex);
}

void* teacher_thread(void* args) {
    int* numbers = (int*)args;
    int allowed_drive_time = numbers[2];

    int direction = RIGHT_TO_LEFT;

    // While children still need to pass
    //   - NOTE this will have to be set correctly in main
    while(running) {

        // Signal to all waiting children that it is safe to run in the current direction
        signal_safe_to_run(direction);

        // Allow children to run
        usleep(allowed_drive_time);

        // Signal to all children that the direction is going to be flipped
        signal_unsafe_to_run();

        // Wait for children to leave the field
        wait_until_field_cleared();

        // Flip the direction
        if(direction == LEFT_TO_RIGHT) {
            direction = RIGHT_TO_LEFT;
        } else {
            direction = LEFT_TO_RIGHT;
        }
    }
    return NULL;
}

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
int main(int argc, char* argv[]) {
    if(argc != 2) {
        printf("Usage: playground param_file\n");
        return 1;
    }

    FILE* input = fopen(argv[1], "r");
    if(!input) {
        printf("Error opening file\n");
        return 1;
    }

    // Read in the simulation parameters
    int left_children;
    int right_children;
    int allowed_to_run_time;
    fscanf(input, "%d %d %d", &left_children, &right_children, &allowed_to_run_time);

    current_running_count = left_children + right_children;
    running = true;
    pthread_t teacher;
    pthread_create(&teacher, NULL, teacher_thread, &allowed_to_run_time);

    pthread_t* children = malloc((left_children + right_children) * sizeof(pthread_t));

    int left_params[left_children][4];
    for (int i = 0; i < left_children; i++) {
        fscanf(input, "%d %d %d", &left_params[i][0], &left_params[i][1], &left_params[i][2]);
        left_params[i][3] = LEFT_TO_RIGHT;
        pthread_create(&children[i], NULL, child_thread, left_params[i]);
    }
    // Left side simulation parameters
    // for(int i = 0; i < left_children; i++) {
    //     int crossing_time;
    //     int resting_time;
    //     int crossing_count;
    //     fscanf(input, "%d %d", &crossing_time, &resting_time, &crossing_count);
    // }

    int right_params[right_children][4];
    for (int i = 0; i < right_children; i++) {
        fscanf(input, "%d %d %d", &right_params[i][0], &right_params[i][1], &right_params[i][2]);
        right_params[i][3] = RIGHT_TO_LEFT;
        pthread_create(&children[left_children + i], NULL, child_thread, right_params[i]);
    }
    // Right side simulation parameters
    // for(int i = 0; i < right_children; i++) {
    //     int crossing_time;
    //     int resting_time;
    //     int crossing_count;
    //     fscanf(input, "%d %d", &crossing_time, &resting_time, &crossing_count);
    // }

    for (int i = 0; i < left_children + right_children; i++) {
        pthread_join(children[i], NULL);
    }

    running = false;
    pthread_join(teacher, NULL);

    free(children);

    fclose(input);

    return 0;
}
