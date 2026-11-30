#pragma once
#include <iostream>
#include <string>
#include <pthread.h>
#include <stdlib.h>
#include <cstring>
#include <functional>

namespace lzh
{
    static int number = 1;

    template <class T>
    class Thread
    {
        using func_t = std::function<void(T)>;

    public:
        Thread(func_t func,T data)
            : _tid(0), _is_detach(false), _is_running(false), _func(func)
        {
            _name = "thread-" + std::to_string(number++);
        }

        // 如果routine是成员函数，默认第一个参数是this!
        static void *Routine(void *args)
        {
            Thread<T> *Self = static_cast<Thread<T> *>(args);

            pthread_setname_np(Self->_tid, Self->_name.c_str());

            Self->_func(Self->_data);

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
                std::cerr << "create thread error" << strerror(n) << std::endl;
                return false;
            }
            // 线程默认不分离

            _is_running = true;

            return true;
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
                    std::cout << "cancel success!" << std::endl;
                    _is_running = false;
                }
                else
                {
                    std::cout << "cancel error!" << strerror(n) << std::endl;
                    return;
                }
            }
        }

        void Join()
        {
            if (_is_detach)
            {
                std::cout << "thread has datched!" << std::endl;
                return;
            }

            // 回收线程
            int n = pthread_join(_tid, nullptr);
            if (n == 0)
                std::cout << "join success!" << std::endl;
            else
                std::cout << "join error" << std::endl;
        }

        ~Thread() {}

    private:
        pthread_t _tid;
        bool _is_detach;
        bool _is_running;
        std::string _name;
        func_t _func; // 回调函数
        T _data;
    };
}