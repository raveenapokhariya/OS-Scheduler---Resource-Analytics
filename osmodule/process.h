#ifndef PROCESS_H
#define PROCESS_H

struct Process 
{
    int pid;
    int at;       // Arrival Time
    int bt;       // Burst Time
    int priority; // Smaller number = higher priority

    int ct = 0;   // Completion Time
    int tat = 0;  // Turnaround Time
    int wt = 0;   // Waiting Time
    int rt = -1;  // Response Time; -1 means not started
};

#endif