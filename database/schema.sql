
CREATE DATABASE IF NOT EXISTS os_analytics;
USE os_analytics;

-- Table 1: Each scheduling simulation
CREATE TABLE scheduling_runs (
    run_id INT AUTO_INCREMENT PRIMARY KEY,
    algorithm VARCHAR(30) NOT NULL,
    time_quantum INT DEFAULT NULL,
    process_count INT NOT NULL,
    avg_waiting_time DOUBLE,
    avg_turnaround_time DOUBLE,
    avg_response_time DOUBLE,
    cpu_utilization DOUBLE,
    throughput DOUBLE,
    context_switches INT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
) ENGINE=InnoDB;

-- Table 2: Processes used in each simulation
CREATE TABLE processes (
    process_id INT AUTO_INCREMENT PRIMARY KEY,
    run_id INT NOT NULL,
    pid INT NOT NULL,
    arrival_time INT NOT NULL,
    burst_time INT NOT NULL,
    priority INT DEFAULT 0,

    UNIQUE (run_id, pid),

    FOREIGN KEY (run_id)
        REFERENCES scheduling_runs(run_id)
        ON DELETE CASCADE
) ENGINE=InnoDB;

-- Table 3: Calculated results for each process
CREATE TABLE scheduling_results (
    result_id INT AUTO_INCREMENT PRIMARY KEY,
    run_id INT NOT NULL,
    pid INT NOT NULL,
    completion_time INT NOT NULL,
    turnaround_time INT NOT NULL,
    waiting_time INT NOT NULL,
    response_time INT NOT NULL,

    UNIQUE (run_id, pid),

    FOREIGN KEY (run_id, pid)
        REFERENCES processes(run_id, pid)
        ON DELETE CASCADE
) ENGINE=InnoDB;
