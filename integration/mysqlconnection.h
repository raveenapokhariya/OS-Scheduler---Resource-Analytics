
#ifndef MYSQLCONNECTION_H
#define MYSQLCONNECTION_H

#include <string>
#include <vector>
#include "../osmodule/process.h"

class MySQLConnection {
private:
    class Impl;
    Impl* db;

public:
    MySQLConnection();

    bool connectDB();

    int saveSchedulingRun(
        const std::string& algorithm,
        int quantum,
        const std::vector<Process>& processes
    );

    void closeDB();

    ~MySQLConnection();
};

#endif
