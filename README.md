# OS Scheduler and Resource Analytics

Web page -> Flask backend (web/app.py) -> C++ scheduling engine (osmodule) -> MySQL (database).

## Run
Needs Python 3, g++ (on PATH) and, for saved history, MySQL.
1. `mysql -u root -p < database/schema.sql` (once; in MySQL Workbench, open and execute schema.sql)
2. `pip install -r web/requirements.txt`
3. Set the password: PowerShell `$env:MYSQL_PASSWORD="yourpass"`, Linux/Mac `export MYSQL_PASSWORD=yourpass`
4. `python web/app.py`, then open http://127.0.0.1:5000

The simulator works without MySQL; only history is disabled.

## Features
FCFS, SJF, SRTF, Priority and Round Robin; Gantt chart with idle time; waiting, turnaround and response time; CPU utilization, throughput, context switches; algorithm comparison; run history.

## Viva points
- SJF, SRTF, FCFS, Priority and RR differ in whether they preempt: only SRTF and RR do.
- SRTF gives the lowest average waiting time but can starve long processes; so can Priority (fix: aging).
- A small RR quantum improves response time but adds context switches.
- Context switch overhead is counted, not added to the time.
