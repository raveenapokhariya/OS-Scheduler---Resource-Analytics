USE os_analytics;
SELECT * FROM scheduling_runs;
SELECT * FROM processes;
SELECT * FROM scheduling_results;
SELECT
    r.algorithm,
    p.pid,
    p.arrival_time,
    p.burst_time,
    s.completion_time,
    s.turnaround_time,
    s.waiting_time,
    s.response_time
FROM scheduling_runs r
JOIN processes p
    ON r.run_id = p.run_id
JOIN scheduling_results s
    ON p.run_id = s.run_id
   AND p.pid = s.pid
ORDER BY r.run_id, p.pid;
SELECT
    algorithm,
    avg_waiting_time,
    avg_turnaround_time,
    avg_response_time
FROM scheduling_runs
ORDER BY avg_waiting_time ASC;