#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <vector>
#include "process.h"

// Gantt chart slice: process pid ran from start to end
struct Slice { int pid, start, end; };
extern std::vector<Slice> timeline;

std::vector<Process> fcfs(std::vector<Process> p);
std::vector<Process> sjf(std::vector<Process> p);
std::vector<Process> srtf(std::vector<Process> p);
std::vector<Process> priorityScheduling(std::vector<Process> p);
std::vector<Process> roundRobin(
    std::vector<Process> p, int quantum
);

#endif
