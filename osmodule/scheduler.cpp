#include "scheduler.h"
#include <algorithm>
#include <queue>
#include <climits>

using namespace std;

vector<Slice> timeline;

static void record(int pid, int start, int end) {
    if (!timeline.empty() && timeline.back().pid == pid && timeline.back().end == start)
        timeline.back().end = end;
    else
        timeline.push_back({pid, start, end});
}

// FCFS: First Come, First Served
vector<Process> fcfs(vector<Process> p) {
    stable_sort(p.begin(), p.end(),
        [](const Process& a, const Process& b) {
            return a.at < b.at;
        });

    int time = 0;

    for (auto& x : p) {
        time = max(time, x.at);
        x.rt = time - x.at;
        record(x.pid, time, time + x.bt);
        time += x.bt;
        x.ct = time;
        x.tat = x.ct - x.at;
        x.wt = x.tat - x.bt;
    }

    return p;
}

// SJF: Non-preemptive Shortest Job First
vector<Process> sjf(vector<Process> p) {
    int n = static_cast<int>(p.size());
    vector<bool> done(n, false);
    int completed = 0, time = 0;

    while (completed < n) {
        int idx = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= time) {
                if (idx == -1 ||
                    p[i].bt < p[idx].bt ||
                    (p[i].bt == p[idx].bt &&
                     p[i].at < p[idx].at)) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            int nextArrival = INT_MAX;

            for (int i = 0; i < n; i++) {
                if (!done[i])
                    nextArrival = min(nextArrival, p[i].at);
            }

            time = nextArrival;
            continue;
        }

        p[idx].rt = time - p[idx].at;
        record(p[idx].pid, time, time + p[idx].bt);
        time += p[idx].bt;
        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;

        done[idx] = true;
        completed++;
    }

    return p;
}

// SRTF: Preemptive Shortest Remaining Time First
vector<Process> srtf(vector<Process> p) {
    int n = static_cast<int>(p.size());
    vector<int> remaining(n);

    for (int i = 0; i < n; i++)
        remaining[i] = p[i].bt;

    int completed = 0, time = 0;

    while (completed < n) {
        int idx = -1;

        for (int i = 0; i < n; i++) {
            if (p[i].at <= time && remaining[i] > 0) {
                if (idx == -1 ||
                    remaining[i] < remaining[idx] ||
                    (remaining[i] == remaining[idx] &&
                     p[i].at < p[idx].at)) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        if (p[idx].rt == -1)
            p[idx].rt = time - p[idx].at;

        record(p[idx].pid, time, time + 1);
        remaining[idx]--;
        time++;

        if (remaining[idx] == 0) {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            completed++;
        }
    }

    return p;
}

// Priority: Non-preemptive; smaller number = higher priority
vector<Process> priorityScheduling(vector<Process> p) {
    int n = static_cast<int>(p.size());
    vector<bool> done(n, false);
    int completed = 0, time = 0;

    while (completed < n) {
        int idx = -1;

        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].at <= time) {
                if (idx == -1 ||
                    p[i].priority < p[idx].priority ||
                    (p[i].priority == p[idx].priority &&
                     p[i].at < p[idx].at)) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            int nextArrival = INT_MAX;

            for (int i = 0; i < n; i++) {
                if (!done[i])
                    nextArrival = min(nextArrival, p[i].at);
            }

            time = nextArrival;
            continue;
        }

        p[idx].rt = time - p[idx].at;
        record(p[idx].pid, time, time + p[idx].bt);
        time += p[idx].bt;
        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;

        done[idx] = true;
        completed++;
    }

    return p;
}

// Round Robin: Each process gets a fixed time quantum
vector<Process> roundRobin(vector<Process> p, int quantum) {
    if (quantum <= 0)
        return p;

    stable_sort(p.begin(), p.end(),
        [](const Process& a, const Process& b) {
            return a.at < b.at;
        });

    int n = static_cast<int>(p.size());
    vector<int> remaining(n);

    for (int i = 0; i < n; i++) {
        remaining[i] = p[i].bt;
        p[i].rt = -1;
    }

    queue<int> ready;
    int time = 0, next = 0, completed = 0;

    while (completed < n) {
        if (ready.empty() && next < n && time < p[next].at)
            time = p[next].at;

        while (next < n && p[next].at <= time) {
            ready.push(next++);
        }

        if (ready.empty())
            continue;

        int idx = ready.front();
        ready.pop();

        if (p[idx].rt == -1)
            p[idx].rt = time - p[idx].at;

        int runTime = min(quantum, remaining[idx]);
        record(p[idx].pid, time, time + runTime);
        time += runTime;
        remaining[idx] -= runTime;

        while (next < n && p[next].at <= time) {
            ready.push(next++);
        }

        if (remaining[idx] > 0) {
            ready.push(idx);
        } else {
            p[idx].ct = time;
            p[idx].tat = p[idx].ct - p[idx].at;
            p[idx].wt = p[idx].tat - p[idx].bt;
            completed++;
        }
    }

    return p;
}
