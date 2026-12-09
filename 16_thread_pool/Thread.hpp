#pragma once
#include <iostream>
#include <string>
#include <pthread.h>
#include <stdlib.h>
#include <cstring>
#include <functional>
#include "Mutex.hpp"
#include "Log.hpp"

namespace ThreadModule
{
    using namespace MutexModule;
    using namespace LogModule;

    using func_t = std::function<void()>;

    static int number = 1; // 非原子

    class Thread
    {
    public:
        Thread(func_t func)
            : _tid(0), _is_detach(false), _is_running(false), _func(func)
        {
            // 加锁，保证number原子
            {
                MutexGuard mutex_guard(_mutex);
                _name = "thread-" + std::to_string(number++);
            }
        }

        // 如果routine是成员函数，默认第一个参数是this!
        static void* Routine(void* args)
        {
            Thread* Self = static_cast<Thread*>(args);

            pthread_setname_np(Self->_tid, Self->_name.c_str());

            Self->_func();

            return nullptr;
        }

        bool Start()
        {
            if (_is_running)
                return false;
            // 创建线程
            int n = pthread_create(&_tid, nullptr, Routine, this);
            if (n != 0)
            {
                LOG(LogLevel::DEBUG) << "create thread error" << strerror(n);
                return false;
            }
            // 线程默认不分离

            _is_running = true;

            return true;
        }

        const std::string GetName()
        {
            return _name;
        }

        void Detach()
        {
            if (_is_detach)
                return;

            _is_detach = true;
            pthread_detach(_tid);
        }

        void Stop()
        {
            if (_is_running)
            {
                int n = pthread_cancel(_tid);
                if (n == 0)
                {
                    LOG(LogLevel::DEBUG) << "cancel success!" << strerror(n);
                    _is_running = false;
                }
                else
                {
                    LOG(LogLevel::DEBUG) << "cancel error!" << strerror(n);
                    return;
                }
            }
        }

        void Join()
        {
            if (_is_detach)
            {
                LOG(LogLevel::DEBUG) << "thread has datched!";
                return;
            }

            // 回收线程
            int n = pthread_join(_tid, nullptr);
            if (n == 0)
                LOG(LogLevel::DEBUG) << "join success!";
            else
                LOG(LogLevel::DEBUG) << "join error!";
        }

        ~Thread() {}

    private:
        pthread_t _tid;
        bool _is_detach;
        bool _is_running;
        std::string _name;
        func_t _func; // 回调函数 -> function对象

        Mutex _mutex;
    };
}