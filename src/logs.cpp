#include <string>
#include <vector>
#include "logs.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <algorithm>
using namespace std;

bool loadLogs(
    const string &filename,
    vector<Log> &logs,
    vector<ErrorLog> &errors)
{

    logs.clear();
    errors.clear();

    ifstream file(filename);

    if (!file.is_open())
    {
        return false;
    }

    string line;

    getline(file, line);

    int linenum = 1;

    while (getline(file, line))
    {

        linenum++;

        istringstream iss(line);

        Log log;
        string timestamp;

        if (!getline(iss, timestamp, ',') ||
            !getline(iss, log.event, ',') ||
            !getline(iss, log.state))
        {

            errors.push_back({linenum,
                              "Missing field"});

            continue;
        }

        size_t pos = 0;

        try
        {

            log.timestamp = stoi(timestamp, &pos);

            if (pos != timestamp.size())
            {

                errors.push_back({linenum,
                                  "Invalid timestamp"});

                continue;
            }

            if (log.timestamp < 0)
            {

                errors.push_back({linenum,
                                  "Negative timestamp"});

                continue;
            }
        }
        catch (const exception &e)
        {

            errors.push_back({linenum,
                              "Timestamp conversion error"});

            continue;
        }

        if (log.event != "LED")
        {

            errors.push_back({linenum,
                              "Unknown event"});

            continue;
        }

        if (log.state != "ON" && log.state != "OFF")
        {

            errors.push_back({linenum,
                              "Unknown state"});

            continue;
        }

        logs.push_back(log);
    }

    return true;
}

void printLogs(const vector<Log> &logs)
{
    for (const Log &log : logs)
    {
        cout << "Time:" << log.timestamp << endl;
        cout << "Event:" << log.event << endl;
        cout << "State:" << log.state << endl;
        cout << "----------------" << endl;
    }
}

void printErrors(const vector<ErrorLog> &errors)
{
    cout << "\n========== Error Report ==========\n";
    if (errors.empty())
    {
        cout << "No errors found!\n";
        return;
    }
    for (const ErrorLog &error : errors)
    {
        cout << "Line " << error.lineNumber << ": " << error.reason << endl;
    }
    cout << "Total errors: "
         << errors.size()
         << endl;
}

Cnt analyseLogs(const vector<Log> &logs)
{

    Cnt n{0, 0};

    for (const Log &log : logs)
    {
        if (log.state == "ON")
            n.cnt_on++;
        else if (log.state == "OFF")
            n.cnt_off++;
    }

    return n;
}

void sortLogs(vector<Log>& logs){
    sort(logs.begin(),logs.end(),[](const Log& a,const Log& b){
        return a.timestamp<b.timestamp;
    });
}

void sortLogsDescending(vector<Log>& logs){
    stable_sort(logs.begin(),logs.end(),[](const Log& a,const Log& b){
        return a.timestamp>b.timestamp;
    });
}

void findLogByTimestamp(const vector<Log>& logs,int timestamp){
    auto it=find_if(logs.begin(),logs.end(),[timestamp](const Log& log){
        return log.timestamp==timestamp;
    });
}

int maxOnDuration(const vector<Log>& logs) {

    int maxDuration = 0;
    int startTime = 0;
    bool isOn = false;

    for (const Log& log : logs) {

        if (log.state == "ON" && !isOn) {
            startTime = log.timestamp;
            isOn = true;
        }

        else if (log.state == "OFF" && isOn) {

            int duration = log.timestamp - startTime;

            if (duration > maxDuration) {
                maxDuration = duration;
            }

            isOn = false;
        }
    }
    return maxDuration;
}

int totalOnDuration(const vector<Log>& logs){
    int startTime=0;
    bool isOn=false;
    int total=0;
    for(const Log& log:logs){
        if(log.state=="ON"&&!isOn){
            startTime=log.timestamp;
            isOn=true;
        }else if(log.state=="OFF"&&isOn){
            total+=log.timestamp-startTime;
            isOn=false;
        }
    }
    return total;
}

double averageOnDuration(const vector<Log>& logs) {
    int startTime = 0;
    int total = 0;
    int cnt = 0;
    bool isOn = false;

    for (const Log& log : logs) {

        if (log.state == "ON" && !isOn) {
            startTime = log.timestamp;
            isOn = true;
        }

        else if (log.state == "OFF" && isOn) {
            total += log.timestamp - startTime;
            cnt++;
            isOn = false;
        }
    }

    if (cnt == 0) {
        return 0.0;
    }

    return static_cast<double>(total) / cnt;
}