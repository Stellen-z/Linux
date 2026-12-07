#pragma once
#include <iostream>
#include <pthread.h>
#include "Mutex.hpp"


namespace CondModule
{
    using namespace MutexModule;
    class Cond
    {
    public:
        Cond()
        {
            int n = pthread_cond_init(&_cond, nullptr);
            if (n != 0)
                throw std::runtime_error("pthread_cond_wait failed");

        }

        // 显式禁用拷贝
        Cond(const Cond&) = delete;
        Cond& operator=(const Cond&) = delete;

        void Wait(Mutex& mutex)
        {
            int n = pthread_cond_wait(&_cond, mutex.GetMutex());
            if (n != 0)
                std::cerr << "pthread_cond_wait fail" << std::endl;
        }

        void Signal()
        {
            int n = pthread_cond_signal(&_cond);
            if (n != 0)
                std::cerr << "pthread_cond_signal fail" << std::endl;
        }

        void Broadcast()
        {
            int n = pthread_cond_broadcast(&_cond);
            if (n != 0)
                std::cerr << "pthread_cond_broadcast fail" << std::endl;
        }

        ~Cond()
        {
            pthread_cond_destroy(&_cond);
        }

    private:
        pthread_cond_t _cond;
    };
}