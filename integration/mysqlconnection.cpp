
#include "mysqlconnection.h"
#include <algorithm>
#include <iostream>

#include <iostream>
#include <numeric>

#include <mysql_driver.h>
#include <mysql_connection.h>

#include <cppconn/connection.h>
#include <cppconn/exception.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/statement.h>

using namespace std;

class MySQLConnection::Impl {
public:
    sql::Connection* con = nullptr;
};

MySQLConnection::MySQLConnection() {
    db = new Impl();
}

bool MySQLConnection::connectDB() {

    try {

        sql::mysql::MySQL_Driver* driver =
            sql::mysql::get_mysql_driver_instance();

        db->con = driver->connect(
            "tcp://127.0.0.1:3306",
            "root",
            "Raveena_19"
        );

        db->con->setSchema("os_analytics");

        cout << "\nMySQL Connected Successfully!\n";

        return true;
    }
    catch (sql::SQLException& e) {

        cout << "\nDatabase Connection Failed!\n";
        cout << e.what() << endl;

        return false;
    }
}

int MySQLConnection::saveSchedulingRun(
    const string& algorithm,
    int quantum,
    const vector<Process>& processes
) {

    if (db->con == nullptr || processes.empty()) {
        return -1;
    }

    try {

        int n = static_cast<int>(processes.size());

        double totalWT = 0;
        double totalTAT = 0;
        double totalRT = 0;

        int totalBurst = 0;
        int maxCompletion = 0;

        for (const auto& p : processes) {

            totalWT += p.wt;
            totalTAT += p.tat;
            totalRT += p.rt;

            totalBurst += p.bt;
            maxCompletion = max(maxCompletion, p.ct);
        }

        double avgWT = totalWT / n;
        double avgTAT = totalTAT / n;
        double avgRT = totalRT / n;

        double cpuUtilization =
            (maxCompletion > 0)
            ? (static_cast<double>(totalBurst) /
               maxCompletion) * 100.0
            : 0;

        double throughput =
            (maxCompletion > 0)
            ? static_cast<double>(n) / maxCompletion
            : 0;

        db->con->setAutoCommit(false);

        // STEP 1: Insert scheduling run

        sql::PreparedStatement* runStmt =
            db->con->prepareStatement(
                "INSERT INTO scheduling_runs "
                "(algorithm, time_quantum, process_count, "
                "avg_waiting_time, avg_turnaround_time, "
                "avg_response_time, cpu_utilization, throughput) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?)"
            );

        runStmt->setString(1, algorithm);
        runStmt->setInt(2, quantum);
        runStmt->setInt(3, n);

        runStmt->setDouble(4, avgWT);
        runStmt->setDouble(5, avgTAT);
        runStmt->setDouble(6, avgRT);
        runStmt->setDouble(7, cpuUtilization);
        runStmt->setDouble(8, throughput);

        runStmt->executeUpdate();

        delete runStmt;

        // STEP 2: Get generated run_id

        sql::Statement* idStmt =
            db->con->createStatement();

        sql::ResultSet* rs =
            idStmt->executeQuery("SELECT LAST_INSERT_ID()");

        int runId = -1;

        if (rs->next()) {
            runId = rs->getInt(1);
        }

        delete rs;
        delete idStmt;

        if (runId <= 0) {
            throw sql::SQLException("Could not get run_id");
        }

        // STEP 3: Insert process details

        sql::PreparedStatement* processStmt =
            db->con->prepareStatement(
                "INSERT INTO processes "
                "(run_id, pid, arrival_time, burst_time, priority) "
                "VALUES (?, ?, ?, ?, ?)"
            );

        for (const auto& p : processes) {

            processStmt->setInt(1, runId);
            processStmt->setInt(2, p.pid);
            processStmt->setInt(3, p.at);
            processStmt->setInt(4, p.bt);
            processStmt->setInt(5, p.priority);

            processStmt->executeUpdate();
        }

        delete processStmt;

        // STEP 4: Insert scheduling results

        sql::PreparedStatement* resultStmt =
            db->con->prepareStatement(
                "INSERT INTO scheduling_results "
                "(run_id, pid, completion_time, "
                "turnaround_time, waiting_time, response_time) "
                "VALUES (?, ?, ?, ?, ?, ?)"
            );

        for (const auto& p : processes) {

            resultStmt->setInt(1, runId);
            resultStmt->setInt(2, p.pid);
            resultStmt->setInt(3, p.ct);
            resultStmt->setInt(4, p.tat);
            resultStmt->setInt(5, p.wt);
            resultStmt->setInt(6, p.rt);

            resultStmt->executeUpdate();
        }

        delete resultStmt;

        // STEP 5: Commit transaction

        db->con->commit();

        db->con->setAutoCommit(true);

        cout << "\n================================\n";
        cout << "DATABASE SAVED SUCCESSFULLY!\n";
        cout << "Run ID: " << runId << endl;
        cout << "Algorithm: " << algorithm << endl;
        cout << "Processes Saved: " << n << endl;
        cout << "================================\n";

        return runId;
    }
    catch (sql::SQLException& e) {

        db->con->rollback();
        db->con->setAutoCommit(true);

        cout << "\nDatabase Insert Error: "
             << e.what() << endl;

        return -1;
    }
}

void MySQLConnection::closeDB() {

    if (db != nullptr && db->con != nullptr) {

        db->con->close();

        delete db->con;

        db->con = nullptr;

        cout << "\nDatabase Connection Closed.\n";
    }
}

MySQLConnection::~MySQLConnection() {

    closeDB();

    delete db;
}
