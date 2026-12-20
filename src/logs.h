#pragma once
#include<string>
#include <vector>


struct Log{
    int timestamp;
    std::string event;
    std::string state;
};

struct ErrorLog{
    int lineNumber;
    std::string reason;
};

struct Cnt
{
    int cnt_on;
    int cnt_off;
};


bool loadLogs(const std::string& filename,std::vector<Log>& logs,std::vector<ErrorLog> &errors);
void printLogs(const std::vector<Log>& logs);
void printErrors(const std::vector<ErrorLog>& errors);
Cnt analyseLogs(const std::vector<Log>& logs);
void sortLogs(std::vector<Log>& logs);
void sortLogsDescending(std::vector<Log>& logs);
void findLogByTimestamp(const std::vector<Log>& logs, int timestamp);
int maxOnDuration(const std::vector<Log>& logs);
int totalOnDuration(const std::vector<Log>& logs);
double averageOnDuration(const std::vector<Log>& logs);