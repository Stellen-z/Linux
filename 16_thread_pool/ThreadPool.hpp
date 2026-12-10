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

    // v2:单例
    template<class T>
    class ThreadPool
    {
    private:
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

        void Start()
        {
            if (_is_running) return;

            _is_running = true;

            for (auto& thread : _threads)
            {
                thread.Start();
                LOG(LogLevel::INFO) << " start a new thread: " << thread.GetName();
            }
        }

        void WakeUpAll()
        {
            {
                MutexGuard mutex_guard(_mutex);
                if (_sleeper_num > 0)
                {
                    _cond.Broadcast();
                    LOG(LogLevel::INFO) << "唤醒所有休眠线程";
                }
            }
        }

        void WakeOne()
        {
            if (_sleeper_num > 0)
            {
                _cond.Signal();
                LOG(LogLevel::INFO) << "唤醒一个休眠线程";
            }
        }

        ThreadPool(const ThreadPool<T>& tp) = delete;
        ThreadPool<T>& operator=(const ThreadPool<T>& tp) = delete;

    public:
        static ThreadPool<T>* GetInstance()
        {
            // 自检锁
            if (_inc == nullptr)
            {
                {
                    MutexGuard lock_guard(_lock);
                    if (_inc == nullptr)
                    {
                        LOG(LogLevel::DEBUG) << "创建单例";
                        _inc = new ThreadPool<T>();
                        // 创建完成之后，inc指向的就是对象!
                        _inc->Start();
                    }
                }

            }

            LOG(LogLevel::DEBUG) << "获取单例";
            return _inc;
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

                    // stop->WakeUpAll,只判断任务会继续睡眠
                    while (_taskq.empty() && _is_running)
                    {
                        _sleeper_num++;
                        _cond.Wait(_mutex);
                        _sleeper_num--; // 此时已经醒了
                    }

                    // 退出条件：队列无任务 && !_is_running
                    if (_taskq.empty() && !_is_running)
                    {
                        LOG(LogLevel::INFO) << name << " 线程退出!";
                        break;
                    }

                    t = _taskq.front();
                    _taskq.pop();
                }
                // 获取任务之后就是线程私有，无需锁
                t();
            }
        }

        void Stop()
        {
            // 线程池没启动
            if (!_is_running) return;

            _is_running = false;

            // 唤醒所有线程
            WakeUpAll();
        }

        void EnQueue(const T& task)
        {
            {
                MutexGuard mutex_guard(_mutex);
                // push + signal
                _taskq.push(task);
            }
            // 不持锁唤醒：醒来直接申请锁
            // 持锁唤醒：醒来直接阻塞在锁上，等主线程释放锁才能申请锁
            WakeOne();
        }

        void Join()
        {
            for (auto& thread : _threads)
            {
                thread.Join();
                LOG(LogLevel::INFO) << "join " << thread.GetName() << "success!";
            }
        }

        ~ThreadPool() {}

    private:
        int _num; // 线程个数
        std::vector<Thread> _threads;
        std::queue<T> _taskq;

        Mutex _mutex;
        Cond _cond;

        bool _is_running;
        int _sleeper_num;

        static ThreadPool<T>* _inc; // 单例
        static Mutex _lock;

    };

    template<class T>
    ThreadPool<T>* ThreadPool<T>::_inc = nullptr;

    template<class T>
    Mutex ThreadPool<T>::_lock;

    // v1
    // template<class T>
    // class ThreadPool
    // {
    // private:
    //     void WakeUpAll()
    //     {
    //         {
    //             MutexGuard mutex_guard(_mutex);
    //             if (_sleeper_num > 0)
    //             {
    //                 _cond.Broadcast();
    //                 LOG(LogLevel::INFO) << "唤醒所有休眠线程";
    //             }
    //         }
    //     }

    //     void WakeOne()
    //     {
    //         if (_sleeper_num > 0)
    //         {
    //             _cond.Signal();
    //             LOG(LogLevel::INFO) << "唤醒一个休眠线程";
    //         }
    //     }

    // public:
    //     ThreadPool(int num = gdefaultnum)
    //     {
    //         // 创建线程
    //         for (int i = 1;i <= num;i++)
    //         {
    //             // lambda是对象，func_t是function<void()>对象，隐式类型转换！
    //             _threads.emplace_back(
    //                 [this]() {
    //                     HandlerTask();
    //                 }
    //             );
    //         }
    //     }

    //     void Start()
    //     {
    //         if (_is_running) return;

    //         _is_running = true;

    //         for (auto& thread : _threads)
    //         {
    //             thread.Start();
    //             LOG(LogLevel::INFO) << " start a new thread: " << thread.GetName();
    //         }
    //     }

    //     void HandlerTask()
    //     {
    //         char name[128];
    //         pthread_getname_np(pthread_self(), name, sizeof(name));
    //         while (1)
    //         {
    //             T t;
    //             {
    //                 MutexGuard mutex_guard(_mutex);

    //                 // stop->WakeUpAll,只判断任务会继续睡眠
    //                 while (_taskq.empty() && _is_running)
    //                 {
    //                     _sleeper_num++;
    //                     _cond.Wait(_mutex);
    //                     _sleeper_num--; // 此时已经醒了
    //                 }

    //                 // 退出条件：队列无任务 && !_is_running
    //                 if (_taskq.empty() && !_is_running)
    //                 {
    //                     LOG(LogLevel::INFO) << name << " 线程退出!";
    //                     break;
    //                 }

    //                 t = _taskq.front();
    //                 _taskq.pop();
    //             }
    //             // 获取任务之后就是线程私有，无需锁
    //             t();
    //         }
    //     }

    //     void Stop()
    //     {
    //         // 线程池没启动
    //         if (!_is_running) return;

    //         _is_running = false;

    //         // 唤醒所有线程
    //         WakeUpAll();
    //     }

    //     void EnQueue(const T& task)
    //     {
    //         {
    //             MutexGuard mutex_guard(_mutex);
    //             // push + signal
    //             _taskq.push(task);
    //         }
    //         // 不持锁唤醒：醒来直接申请锁
    //         // 持锁唤醒：醒来直接阻塞在锁上，等主线程释放锁才能申请锁
    //         WakeOne(); 
    //     }

    //     void Join()
    //     {
    //         for (auto& thread : _threads)
    //         {
    //             thread.Join();
    //             LOG(LogLevel::INFO) << "join " << thread.GetName() << "success!";
    //         }
    //     }

    //     ~ThreadPool() {}

    // private:
    //     int _num; // 线程个数
    //     std::vector<Thread> _threads;
    //     std::queue<T> _taskq;

    //     Mutex _mutex;
    //     Cond _cond;

    //     bool _is_running;
    //     int _sleeper_num;
    // };
}