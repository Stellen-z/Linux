#pragma once
#include <iostream>
#include <semaphore.h>

namespace SemMoudle
{
    static int gdefaultsem = 5;

    class Sem
    {
    public:
        Sem(int n = gdefaultsem)
        {
            sem_init(&_sem, 0, n);
        }

        void P()
        {
            // 申请资源
            int n = sem_wait(&_sem);
            if (n != 0)
                std::cerr << "sem_wait error" << std::endl;
        }

        void V()
        {
            // 释放资源
            int n = sem_post(&_sem);
            if (n != 0)
                std::cerr << "sem_post error" << std::endl;
        }

        ~Sem()
        {
            sem_destroy(&_sem);
        }


    private:
        sem_t _sem;
    };
}