#pragma once
#include <iostream>
#include <vector>
#include <queue>
#include "Log.hpp"
#include "Thread.hpp"
#include "Mutex.hpp"
#include "Cond.hpp"


namespace ThreadPoolModule
{
    using namespace ThreadModule;
    using namespace LogModule;
    using namespace MutexModule;
    using namespace CondModule;

    static const int gdefaultnum = 5;

    template<class T>
    class ThreadPool
    {
    public:
        ThreadPool(int num = gdefaultnum)
        {
            // 创建线程
            for (int i = 1;i <= num;i++)
            {
                // lambda是对象，func_t是function<void()>对象，隐式类型转换！
                _threads.emplace_back(
                    [this]() {
                        HandlerTask();
                    }
                );
            }
        }


        void HandlerTask()
        {
            char name[128];
            pthread_getname_np(pthread_self(), name, sizeof(name));
            while (1)
            {
                T t;
                {
                    MutexGuard mutex_guard(_mutex);
                    while (_taskq.empty())
                    {
                        _cond.Wait(_mutex);
                    }

                    Enable_Console_Log_Strategy();
                    LOG(LogLevel::DEBUG) << name << " is running";

                    t = _taskq.front();
                    _taskq.pop();
                }
                // 获取任务之后就是线程私有，无需锁
                t();
            }
        }

        void Start()
        {
            for (auto& thread : _threads)
            {
                thread.Start();
            }
        }

        void PushTask(const T& task)
        {
            {
                MutexGuard mutex_guard(_mutex);
                // push + signal
                _taskq.push(task);
                // _cond.Signal();
                _cond.Broadcast();
            }
        }

        ~ThreadPool() {}

    private:
        int _num; // 线程个数
        std::vector<Thread> _threads;
        std::queue<T> _taskq;

        Mutex _mutex;
        Cond _cond;
    };
}