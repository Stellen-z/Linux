#pragma once
#include <functional>
#include <iostream>
#include <unistd.h>
#include "Log.hpp"

using namespace LogModule;

using task_t = std::function<void()>;

void DownLoad()
{
    // std::cout << "我是一个下载任务..." << std::endl;
    Enable_Console_Log_Strategy();
    LOG(LogLevel::DEBUG) << "我是一个下载任务...";
    sleep(1); // 假设处理任务比较耗时
}

class Task
{
public:
    Task() = default;

    Task(int x, int y)
        :_x(x), _y(y)
    {
    }

    int X() { return _x; }
    int Y() { return _y; }

    void Execute()
    {
        _result = _x + _y;
    }

    int Result() { return _result; }

    ~Task() {}

private:
    int _x;
    int _y;
    int _result;
};