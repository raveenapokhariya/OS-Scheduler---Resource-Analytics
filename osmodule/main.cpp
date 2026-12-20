#include <iostream>
#include <vector>
#include <iomanip>
#include "scheduler.h"
#include "../integration/mysqlconnection.h"

using namespace std;

void displayResults(const vector<Process>& result) {
    double totalWT = 0, totalTAT = 0, totalRT = 0;
    int n = static_cast<int>(result.size());

    cout << "\nPID\tAT\tBT\tPriority\tCT\tTAT\tWT\tRT\n";

    for (const auto& x : result) {
        cout << "P" << x.pid << '\t'
             << x.at << '\t'
             << x.bt << '\t'
             << x.priority << "\t\t"
             << x.ct << '\t'
             << x.tat << '\t'
             << x.wt << '\t'
             << x.rt << '\n';

        totalWT += x.wt;
        totalTAT += x.tat;
        totalRT += x.rt;
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time: " << totalWT / n;
    cout << "\nAverage Turnaround Time: " << totalTAT / n;
    cout << "\nAverage Response Time: " << totalRT / n << '\n';
}

int main() {
    int n;

    cout << "OS Scheduling & Resource Analytics\n";
    cout << "Enter number of processes: ";
    cin >> n;

    if (!cin || n <= 0 || n > 1000) {
        cout << "Enter a valid process count (1-1000).\n";
        return 1;
    }

    vector<Process> processes(n);

    for (int i = 0; i < n; i++) {
        processes[i].pid = i + 1;

        cout << "\nProcess P" << i + 1 << '\n';
        cout << "Arrival Time: ";
        cin >> processes[i].at;
        cout << "Burst Time: ";
        cin >> processes[i].bt;
        cout << "Priority (smaller = higher): ";
        cin >> processes[i].priority;

        if (!cin || processes[i].at < 0 ||
            processes[i].bt <= 0) {
            cout << "Invalid input. Check arrival and burst times.\n";
            return 1;
        }
    }

    cout << "\n===== Scheduling Menu =====\n";
    cout << "1. FCFS\n";
    cout << "2. SJF (Non-preemptive)\n";
    cout << "3. SRTF (Preemptive)\n";
    cout << "4. Priority (Non-preemptive)\n";
    cout << "5. Round Robin\n";
    cout << "Enter your choice: ";

    int choice;
    cin >> choice;

    if (!cin || choice < 1 || choice > 5) {
        cout << "Invalid choice.\n";
        return 1;
    }

    vector<Process> result;

    int dbQuantum = 0;

    switch (choice) {
        case 1:
            cout << "\nAlgorithm: FCFS\n";
            result = fcfs(processes);
            break;

        case 2:
            cout << "\nAlgorithm: SJF\n";
            result = sjf(processes);
            break;

        case 3:
            cout << "\nAlgorithm: SRTF\n";
            result = srtf(processes);
            break;

        case 4:
            cout << "\nAlgorithm: Priority Scheduling\n";
            result = priorityScheduling(processes);
            break;

        case 5: {
            int quantum;
            cout << "Enter time quantum: ";
            cin >> quantum;

            if (!cin || quantum <= 0) {
                cout << "Quantum must be positive.\n";
                return 1;
            }

            cout << "\nAlgorithm: Round Robin\n";
            result = roundRobin(processes, quantum);
            break;
        }
    }

    displayResults(result);
    return 0;
}
