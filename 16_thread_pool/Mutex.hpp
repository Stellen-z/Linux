#pragma once
#include <iostream>
#include <mutex>
#include <pthread.h>
#include <string>
#include <string.h>

namespace MutexModule
{
    class Mutex
    {
    public:
        Mutex()
        {
            int n = pthread_mutex_init(&_lock, nullptr);
            if (n != 0)
            {
                std::cerr << "mutex fail" << strerror(n) << std::endl;
            }
        }
    
        void Lock()
        {
            int n = pthread_mutex_lock(&_lock);
            if (n != 0)
            {
                std::cerr << "lock fail" << strerror(n) << std::endl;
            }
        }

        void Unlock()
        {
            int n = pthread_mutex_unlock(&_lock);
            if (n != 0)
            {
                std::cerr << "unlock fail" << strerror(n) << std::endl;
            }
        }

        pthread_mutex_t* GetMutex()
        {
            return &_lock;
        }

        ~Mutex()
        {
            int n = pthread_mutex_destroy(&_lock);
            if (n != 0)
            {
                std::cerr << "destroy fail" << strerror(n) << std::endl;
            }
        }

    private:
        pthread_mutex_t _lock;
    };

    // RAII风格的互斥锁
    class MutexGuard
    {
        public:
        MutexGuard(Mutex& mutex)
            :_mutex(mutex)
        {
            _mutex.Lock();
        }

        ~MutexGuard()
        {
            _mutex.Unlock();
        }

        private:
        Mutex& _mutex;
    };
}