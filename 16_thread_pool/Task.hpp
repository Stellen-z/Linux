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
    LOG(LogLevel::DEBUG) << "我是一个下载任务...";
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