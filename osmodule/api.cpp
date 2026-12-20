// Engine used by the web backend. stdin: algo quantum n, then "at bt priority" per process. stdout: JSON
#include <iostream>
#include <string>
#include <algorithm>
#include "scheduler.h"
using namespace std;

int main() {
    string a; int q, n;
    if (!(cin >> a >> q >> n) || n < 1 || n > 100) return 1;
    vector<Process> p(n);
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        if (!(cin >> p[i].at >> p[i].bt >> p[i].priority)) return 1;
    }
    auto r = a == "FCFS" ? fcfs(p) : a == "SJF" ? sjf(p) : a == "SRTF" ? srtf(p)
           : a == "Priority" ? priorityScheduling(p) : roundRobin(p, q);
    sort(r.begin(), r.end(), [](const Process& x, const Process& y) { return x.pid < y.pid; });

    cout << "{\"processes\":[";
    for (int i = 0; i < n; i++) {
        auto& x = r[i];
        cout << (i ? "," : "") << "{\"pid\":" << x.pid << ",\"at\":" << x.at << ",\"bt\":" << x.bt
             << ",\"priority\":" << x.priority << ",\"ct\":" << x.ct << ",\"tat\":" << x.tat
             << ",\"wt\":" << x.wt << ",\"rt\":" << x.rt << "}";
    }
    cout << "],\"timeline\":[";
    for (size_t i = 0; i < timeline.size(); i++)
        cout << (i ? "," : "") << "{\"pid\":" << timeline[i].pid << ",\"start\":" << timeline[i].start
             << ",\"end\":" << timeline[i].end << "}";
    cout << "]}";
}
