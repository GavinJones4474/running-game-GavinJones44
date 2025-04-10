[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/3zUfkhSQ)
## Introduction

The purpose of this assignment is to design, code, and test a program that uses multi-threading with synchronization mechanisms.

Work on the assignment is to be done ***individually***.  You are welcome to collaborate with class members, but the project must be your own work.

## Background and References

You will be using threads for this assignment.  The assignment will simulate an environment using multiple "actors", each implemented using a separate thread (see details below).  Additional threads can be created as needed but are not necessary.  You will have to control access to the shared variables and critical sections using synchronization primitives (semaphores, mutex locks, condition variables).

The following man pages might be helpful for review:

- man pthreads
- man sem_overview
- man usleep
- man sem_wait
- man sem_post
- man pthread_mutex_lock
- man pthread_mutex_unlock
- man pthread_cond_wait
- man pthread_cond_signal
- man pthread_cond_broadcast

***NOTE:*** In order to view the man pages for the pthread library, they must be installed.   You can do that by running the command:

```text
sudo apt-get install manpages-posix manpages-posix-dev
```

You will be using command line arguments for this assignment.  The following tutorial might be helpful:

- https://www.tutorialspoint.com/cprogramming/c_command_line_arguments.htm

## Project Description

Imagine a field of children on a playground.  Children stand on one side or the other and run across to the opposite side.  A teacher on the playground, concerned about safety, wants to make sure that children don't run into each other, so he/she develops a set of rules.

1. The children are divided up into two groups, some start on the left side of the field, and the others start on the right side
2. The teacher announces a side (left or right), telling the students which side can run across the field
3. At this point children on the corresponding side can run across the field
4. Once they reach the other side of the field they have to stop and rest before joining the other group of students.
5. After a set amount of time, the teacher announces to stop running.
6. At this point, there might be some children still running if they haven't made to the other side yet.  So the teacher and all the children not running, must wait for everyone to finish running to the other side.
7. Once all the current children have reached the other side, the teacher can announce the other side can run across the field.
8. Each child must run across the field a set number of times before the game is over.

Your job is to simulate this game for the children and the teacher using separate threads.  In your simulation, ***EACH*** child ***MUST*** be implemented using a separate thread and a single thread ***MUST*** be used to simulate the teacher.

For safety reasons:
- Children can only run across the field from the side the teacher calls
- The teacher must announce which direction can run, when it is not safe to run, ***AND*** wait for the field to be cleared of children before announcing the other side can run.

Additionally:
- The field is unlimited in size, this is perhaps impractical in reality but for the purpose of this assignment all children can run across at the same time assuming it is safe for them to run in the right direction.
- Each child runs at a different speed, so it takes a different amount of time for each child to reach the other side.

For example, in the following picture:
- The teacher has announced that the children on the right side can run to the left.  All the children on the left side must wait.
- Three children have previously arrived on the left side and are resting.
- Threre is one child on the right who previously arrive and is resting.

![Running1](running1.png)

After some time passes, in the following picture:
- One child had reached the left side and is resting.
- One of the resting children finished resting and joined the left side ready to run.
  - He/She cannot start running until the teacher announces that it is safe.
- The teacher has announced that all children should stop entering the field.
- At this point no more children on the right side can start running.
  - The teacher must wait for all the children to reach the other side before announcing the children on the left side can start running.
- The child previously resting on the right is done resting but can't cross because the teacher indicated it is not safe.

![Running2](running2.png)

### Parameters

Your program must simulate the field until the game is over.  Simulation parameters will be given to you in a text file.  The path to this file will be given on the ***command line***.  For example:

```c
./playground ../samples/sample1_input.txt
```

The format for the text file will be as follows:

- The first line will contain three numbers
  - The first is the number of children initially on the left side of the field
  - The second is the number of children initially on the right side of the field
  - The third is the amount of time (in microseconds) the teacher lets the children run in one direction before the announcing that they should stop
- The next lines correspond to the children initially on the left side of the field.  There will be one line for each.  Each line contains three integers
  - The first is the amount of time (in microseconds) it takes for the child to run across the field
  - The second is the amount of time (in microseconds) the child needs to rest before he/she can run back in the other direction 
  - The third is the total number of times the child wants to cross the field before they are done playing
- The next lines correspond to the children initially on the right side of the field.  There will be one line for each.  Each line contains two integers
  - The first is the amount of time (in microseconds) it takes for the child to run across the field
  - The second is the amount of time (in microseconds) the child needs to rest before he/she can run back in the other direction

All numbers in the line will be separated by spaces.  Here is an example:

```text
4 3 100
10 200 10
10 50 5
8 300 4
2 100 20
20 40 4
10 50 7
30 10 2
```

The parameters in this file says to simulate the running game with:

- 4 children initially on the left side of the field
- 3 Children initially on the right side of the field
- Children can run in one direction for 100 microseconds before the teacher announces to stop to prepare for the other direction
- There can be at most 3 children in the field
- Child 1 (initially on the left side) can run across the field in 10 microseconds and waits 200 microseconds between crossings
- Child 2 (initially on the left side) can run across the field in 10 microseconds and waits 50 microseconds between crossings
- Child 3 (initially on the left side) can run across the field in 8 microseconds and waits 300 microseconds between crossings
- Child 4 (initially on the left side) can run across the field in 2 microseconds and waits 100 microseconds between crossings
- Child 5 (initially on the right side) can run across the field in 20 microseconds and waits 40 microseconds between crossings
- Child 6 (initially on the right side) can run across the field in 10 microseconds and waits 50 microseconds between crossings
- Child 7 (initially on the right side) can run across the field in 30 microseconds and waits 10 microseconds between crossings

Fast kids, I know right?

### Assumptions

- There will always be at least one child.
  - The other side of the field might be empty, however.
- The number of times a single child must run across the field will always be greater than zero.
- The time it takes a child to run across the field will always be greater than zero
- The time a child must rest will always be greater than zero.
- When a child has finished crossing all the times they need, they will leave the field and wait for everyone else.

### Development Requirements

Each child ***MUST*** be implemented as a separate thread.  The teacher ***MUST*** be implemented as a single thread.
- You are welcome to use the same or different thread functions as appropriate
- You will need to use synchronization mechanisms to control access to the field
  - You are welcome to use any synchronization mechanism that makes sense - mutex locks, semaphores, condition variables, etc.

The game starts with all children lined up on their corresponding side of the field.  The teacher initially announces that children can run from right to left.

Safety is important, the teacher can't allow children to run both ways at the same time.  Furthermore, when the teacher wants to change the direction that the children run, make sure all children in the field exit before you let children run in the other direction.  The timer for changing direction doesn't start until the last child leaves the field.

### Statistics Tracking

- Every time a child starts running through the field, print out the child's identifier, the direction he/she is running, the number of crossings left for the child, and the current number of children running across the field.
- Every time a child reaches the other side of the field, print out the child's identifier, the direction he/she was running, and the number of children running across the field.
- Every time the direction changes, or becomes unsafe, print out a message indicating the new direction.
- Print a message indicating when the teacher sees that the field is clear.
- You will also have to keep a record of wait time for the child.  In other words, how long a child that wants to run across the field but must wait until it gets a chance to cross.  Do ***NOT*** record the resting time for a child (the time the child rests once he/she crosses the field).  Print the wait time for each child when the simulation ends.

Sample input and output files have been provided for you.

***NOTE:*** Due to the seeming randomness of threads, the sample output might not match your output exactly.  Your output will be correct as long as the output makes sense logically.

***NOTE:*** You may notice for cases where the children have a short time to run that the teacher ends up flipping the running direction a couple of times at the end of the simulation.  This behavior is OK.

### Additional Requirements

- Do ***NOT*** include source files inside each other via ```#include```.  The ```#include``` preprocessor macro should only be used for header files
- You ***must*** put all source code in a ```src``` directory.
- You ***must*** submit a make file in your ```src``` directory that will build ***ALL*** executables by just typing ```make``` on the command line
  - Research make files on how to correctly create more than one executable from a single make file.

### Code Structure

Code must follow style guidelines as defined in the course material.

## Getting Started

The following files have been provided for you in your repository:

- [src/main.c](src/main.c) - source code for the main routine
- [samples/sample1_input.txt](samples/sample1_input.txt) - sample input file - Example given above
- [samples/sample1_output.txt](samples/sample1_output.txt) - output for sample1_input.txt
- [samples/sample2_input.txt](samples/sample2_input.txt) - sample input file - Small number of children
- [samples/sample2_output.txt](samples/sample2_output.txt) - output for sample2_input.txt
- [samples/sample3_input.txt](samples/sample3_input.txt) - sample input file - Lots of children, long time to run
- [samples/sample3_output.txt](samples/sample3_output.txt) - output for sample3_input.txt
- [samples/sample4_input.txt](samples/sample4_input.txt) - sample input file - Lots of children, short time to run
- [samples/sample4_output.txt](samples/sample4_output.txt) - output for sample4_input.txt

Feel free to create additional functions and files as needed to run your simulation.  Consider dividing up code into separate files.  Use header files as needed.  Do ***NOT*** forget to use include guards in your header files.

At the top of ***EACH SOURCE FILE*** include a comment block with your name, assignment name, and section number.

***SUBMISSION REQUIREMENTS:*** You must submit with your source code a ```Makefile``` which can be used to build your program.  Your program must compile without error ***AND*** without warnings.  Your ```Makefile``` must create a single executable called ```playground```

## Hints and Tips

### Reading in the simulation parameters

- You are requires to read in the parameters via an input file as described above.  The name of the file will be provided on the ***command line***.

- You can use this ```fscanf``` to read in all the numbers you need from the file.  It takes care of all the white space for you.  So, to read your file you can start with:

  ```c
  #include <stdio.h>
  
  int main(int argc, char* argv[]) {
  
      FILE* input = fopen(argv[1], "r");
  
      // Read in the simulation parameters
      int left_children;
      int right_children;
      int allowed_to_run_time;
      fscanf(input, "%d %d %d %d %d", &left_children, &right_children, &allowed_to_run_time);
  
      // Left side simulation parameters
      for(int i = 0; i < left_children; i++) {
          int crossing_time;
          int resting_time;
          int crossing_count;
          fscanf(input, "%d %d", &crossing_time, &resting_time, &crossing_count);
      }
  
      // Right side simulation parameters
      for(int i = 0; i < right_children; i++) {
          int crossing_time;
          int resting_time;
          int crossing_count;
          fscanf(input, "%d %d", &crossing_time, &resting_time, &crossing_count);
      }
      
      fclose(input);
  
      return 0;
  }
  ```

  You will need to figure out how to manage the values once they are read in and handle any errors, of course.

### Simulation Outline

You are required to use threads to represent each child along with the teacher.

The following code might be helpful to start for the child thread:

```c
#define RIGHT_TO_LEFT 0
#define LEFT_TO_RIGHT 1

void* child_thread(void* args) {
    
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
```

- ```wait_until_safe_to_run``` forces the child thread to wait until signaled that it is safe to drive in the requested direction.
  - Returns the amount of time the child waited
- ```signal_enter_field``` notifies that a child has entered the field in the indicated direction.
- ```signal_exit_field``` notifies that the child has reached the other size

***NOTE:*** you will also have to keep track of statistics for wait time.  Essentially how long does the child thread spend in the ```wait_until_safe_to_run``` and ```signal_enter_field```?

You are required to use a thread to simulate the teacher.  The following might be helpful to start out for the teacher thread:

```c
#define RIGHT_TO_LEFT 0
#define LEFT_TO_RIGHT 1

boolean running = false;

void* teacher_thread(void* args) {
    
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
            direction = RIGH_TO_LEFT;
        } else {
            direction = LEFT_TO_RIGHT;
        }
    }
}
```

- ```signal_safe_to_run``` notifies the waiting children that it is safe to run in the given direction
- ```signal_unsafe_to_run``` notifies all children that the field is unsafe (direction will soon be changed) and nobody should start running across the field
- ```wait_until_field_cleared``` forces the teacher thread to wait until there are no more children in the field

### Time Keeping

To get the elapsed time between two operations can be unintuitive in the C programming language.  It is recommended to use the ```clock_gettime``` system call, which returns the current system time in nanoseconds, but the values are returned in a struct.  The following function can be used to retrieve the current time on the system in nanoseconds.  This is similar to the Java ```Java.lang.System.nanoTime()``` method.

```c
#include <time.h>

#define NS_PER_SEC 1000000000

unsigned long gettime_ns() {
	struct timespec ts;
	clock_gettime(CLOCK_REALTIME, &ts);
	return ts.tv_sec * NS_PER_SEC + ts.tv_nsec;
}
```

For additional information on ```clock_gettime``` see the man page: https://man7.org/linux/man-pages/man3/clock_gettime.3.html

### Additional Tips and Requirements

- As the number of threads is dynamic (specified in the parameter file), you will need to figure out a way to store a dynamic number of statistics.  Don't forget to free your mallocs!
- You will need to use concurrency mechanisms for synchronization.
  - Semaphores store their count; you can use this to count items in a warming tray.
  - Mutex locks store their owner and allow only one thread to obtain the lock.
  - Condition variables combine a mutex lock with a condition that is either true or false.
  - Do ***NOT*** use empty 'while' loops to wait.
- Don't forget to synchronize access to the field.  Children should not run in both directions at the same time.
- You will need to figure out how to stop the game when all children have finished all their crossings.  This may take some thought to figure out how to do it correctly to avoid memory leaks.
  - Do ***NOT*** forget to join your threads and free the mallocs.
- The parameter passed to a thread function is a ```void*``` pointer.  Make sure that if you are passing the address of variables on the stack that the value is still good when the thread needs it.  Pointers to local variables declared on the stack will become invalid when the stack frame is freed when the function returns.

## Testing and Debugging

Feel free to use the samples included in your repository to get you started with testing.  Creating a file with simpler parameters (fewer children) might help you debug.

***SUBMISSION REQUIREMENT:***
- You must fully test your simulator.  As part of your submission, you must create test cases of your own simulation parameter files to show that you adequately tested your program.  Don't forget to test small configuration, large configuration, and boundary cases.
- With each test case include documentation describing what it is testing.

### Debugging

See the course debugging tips for using ```gdb``` and ```valgrind``` to help with debugging.

Your program must be free of run-time errors and memory leaks.

## Deliverables

When you are ready to submit your assignment prepare your repository:

- Make sure your name, assignment name, and section number are contained in all files in your submission - in comment block of source file(s)
- Make sure all source and header files are in your ```src``` directory ***ONLY***.
- Make sure you cite your sources.
- Make sure your assignment code is commented thoroughly and follows the coding standard.
- Include in your submission, a set of suggestions for improvement and/or what you enjoyed about this assignment.
- Make sure all files are committed and pushed to the main branch of your repository.

***NOTE***: Do not forget to 'add', 'commit', and 'push' all new files and changes to your repository before submitting.

### Additional Submission Notes

If/when using resources from material outside what was presented in class (e.g., Google search, Stack Overflow, etc.) document the resource used in your submission.  Include exact URLs for web pages where appropriate.

***NOTE:*** Sources that are not original research and/or unreliable sources are not to be used.  For example:

- Wikipedia is not a reliable source, nor does it present original research: [https://en.wikipedia.org/wiki/Wikipedia:Wikipedia_is_not_a_reliable_source](https://en.wikipedia.org/wiki/Wikipedia:Wikipedia_is_not_a_reliable_source)
- ChatGPT is not a reliable source: [https://thecodebytes.com/is-chatgpt-reliable-heres-why-its-not/](https://thecodebytes.com/is-chatgpt-reliable-heres-why-its-not/)

You should ensure that your program compiles without warnings (using -Wall) or errors prior to submitting.  Make sure your code is well documented (inline comments for complex code as well as comment blocks on functions).  Make sure you check your code against the style guidelines.

To submit, copy the URL for your repository and submit the link to Canvas.

## Grading Criteria

- (5 Points) Submitted files follow submission guidelines
  - Only the requested files were submitted
  - Files are contain name, assignment, section
  - Sources outside of course material are cited
- (5 Points) Suggestions
  - List of suggestions for improvement and/or what you enjoyed about this assignment
- (10 Points) Code standard
  - Code compiles without errors or warnings
  - Code is formatted and commented per the course coding standard
- (5 Points) Memory management
  - Code contains no memory leaks
- (15 Points) Submitted test cases are documented and adequately test your program
- (60 Points) Program passes instructors test cases