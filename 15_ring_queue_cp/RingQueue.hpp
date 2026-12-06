#pragma once
#include <iostream>
#include "MutexModule.hpp"
#include "Sem.hpp"
#include <vector>

using namespace MutexModule;
using namespace SemMoudle;

const static int gdefaultcap = 5;

template<class T>
class RingQueue
{
public:
    RingQueue(int cap = gdefaultcap)
        :_cap(cap),_v(cap),_blank_sem(cap), _pstep(0), _data_sem(0), _cstep(0)
    {
    }

    void EnQueue(const T& in)
    {
        // 生产者申请信号量
        _blank_sem.P();
        {
            // 先申请资源，再加锁
            MutexGuard mutex_guard(_pmutex);

            _v[_pstep++] = in;
            _pstep %= _cap;
        }
        // 消费者释放信号量
        _data_sem.V();
    }

    void Pop(T& out)
    {
        // 消费者申请信号量
        _data_sem.P();
        {
            MutexGuard mutex_guard(_cmutex);
            out = _v[_cstep++];
            _cstep %= _cap;
        }
        // 生产者释放信号量
        _blank_sem.V();
    }

    ~RingQueue() {}

private:
    std::vector<T> _v;
    int _cap;
    // 生产者信号量+下标
    Sem _blank_sem;
    int _pstep;

    // 消费者信号量+下标
    Sem _data_sem;
    int _cstep;

    Mutex _pmutex;
    Mutex _cmutex;
};