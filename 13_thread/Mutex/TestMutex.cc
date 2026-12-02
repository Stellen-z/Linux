#include <iostream>
#include <string>
#include <pthread.h>
#include <unistd.h>
#include <mutex>
#include "MutexModule.hpp"

using namespace lzh;

static int ticket = 10000;

pthread_mutex_t glock = PTHREAD_ADAPTIVE_MUTEX_INITIALIZER_NP;

class ThreadData
{
public:
    ThreadData(const std::string& name, Mutex& lock)
        : _name(name), _lockp(lock)
    {
    }

    ~ThreadData() {}

    std::string _name;
    Mutex& _lockp;

};

void* routine(void* args)
{
    ThreadData* td = static_cast<ThreadData*>(args);
    while (1)
    {
        // 临界区加锁
        // pthread_mutex_lock(&glock);

        // td->_lockp.Lock();

        MutexGuard lock_guard(td->_lockp); // 循环结束自动析构，释放lock -> RAII
        if (ticket > 0)
        {
            usleep(1000);
            printf("%s sells ticket: %d\n", td->_name.c_str(), ticket);
            --ticket;

            // 使用完解锁
            // pthread_mutex_unlock(&glock);
            // td->_lockp.Unlock();
        }
        else
        {
            // pthread_mutex_unlock(&glock);
            // td->_lockp.Unlock();
            break;
        }

    }

    return nullptr;
}

int main()
{
    pthread_t t1, t2, t3, t4, t5;

    pthread_mutex_t lock;
    Mutex mlock{};

    ThreadData* td1 = new ThreadData("Thread-1", mlock);
    pthread_create(&t1, nullptr, routine, td1);

    ThreadData* td2 = new ThreadData("Thread-2", mlock);
    pthread_create(&t2, nullptr, routine, td2);

    ThreadData* td3 = new ThreadData("Thread-3", mlock);
    pthread_create(&t3, nullptr, routine, td3);

    ThreadData* td4 = new ThreadData("Thread-4", mlock);
    pthread_create(&t4, nullptr, routine, td4);

    ThreadData* td5 = new ThreadData("Thread-5", mlock);
    pthread_create(&t5, nullptr, routine, td5);

    pthread_join(t1, nullptr);
    pthread_join(t2, nullptr);
    pthread_join(t3, nullptr);
    pthread_join(t4, nullptr);

    return 0;
}