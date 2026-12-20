#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include "logs.h"
using namespace std;


int main() {
    string filename="C:\\Users\\12988\\Desktop\\Labmate\\data\\session003.txt";
    vector<Log> logs;
    vector<ErrorLog> errors;
    if(!loadLogs(filename,logs,errors)){
        return 1;
    }
    sortLogs(logs);
    printLogs(logs);
    printErrors(errors);
    Cnt n=analyseLogs(logs);
    cout<<"ON:"<<n.cnt_on<<endl;
    cout<<"OFF:"<<n.cnt_off<<endl;
    return 0;
}