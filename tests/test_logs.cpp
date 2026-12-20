#include <iostream>
#include <vector>
#include <cassert>
#include <cmath>
#include "../src/logs.h"

using namespace std;

int main() {

    // 测试1：正常情况
    vector<Log> logs1 = {
        {1000, "LED", "ON"},
        {2000, "LED", "OFF"},
        {3000, "LED", "ON"},
        {5000, "LED", "OFF"},
        {6000, "LED", "ON"},
        {10000, "LED", "OFF"}
    };

    assert(totalOnDuration(logs1) == 7000);
    assert(maxOnDuration(logs1) == 4000);
    assert(abs(averageOnDuration(logs1) - 7000.0 / 3) < 0.001);


    // 测试2：没有完整亮灯区间
    vector<Log> logs2 = {
        {1000, "LED", "ON"}
    };

    assert(totalOnDuration(logs2) == 0);
    assert(maxOnDuration(logs2) == 0);
    assert(averageOnDuration(logs2) == 0);


    // 测试3：没有日志
    vector<Log> logs3;

    assert(totalOnDuration(logs3) == 0);
    assert(maxOnDuration(logs3) == 0);
    assert(averageOnDuration(logs3) == 0);


    // 测试4：多次亮灭
    vector<Log> logs4 = {
        {1000, "LED", "ON"},
        {1500, "LED", "OFF"},
        {2000, "LED", "ON"},
        {5000, "LED", "OFF"}
    };

    assert(totalOnDuration(logs4) == 3500);
    assert(maxOnDuration(logs4) == 3000);
    assert(averageOnDuration(logs4) == 1750);


    cout << "All tests passed!" << endl;

    return 0;
}