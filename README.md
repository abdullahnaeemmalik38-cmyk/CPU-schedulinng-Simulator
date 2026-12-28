# CPU-schedulinng-Simulator
# CPU Scheduling Simulator (C)

Operating System project that simulates FCFS, SJF, SRTF, Priority and Round Robin,
prints a text Gantt chart for each and compares average waiting, turnaround and response times.

## Build and run
    gcc -std=c99 -Wall -Wextra -o scheduler scheduler.c
    ./scheduler            (Windows: scheduler.exe)

## Sample input
4 processes as (arrival, burst, priority): (0,7,2) (2,4,1) (4,1,4) (5,4,3); quantum 2.

## Rules
Lower priority number means higher priority. Context-switch time is taken as zero.
