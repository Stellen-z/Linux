#pragma once
#include <iostream>
#include <string>
#include <queue>
#include <pthread.h>

static const size_t feault_number = 5;

template<class T>
class BlockQueue
{
private:
    bool IsFull() { return _cap == _q.size(); }
    bool IsEmpty() { return _q.empty(); }

public:
    BlockQueue(size_t cap = feault_number)
        :_cap(cap), _csleep_num(0), _psleep_num(0)
    {
        pthread_mutex_init(&_mutex,nullptr);
        pthread_cond_init(&_full_cond,nullptr);
        pthread_cond_init(&_empty_cond,nullptr);
    }

    void EnQueue(const T& data)
    {
        // 访问临界资源，加锁
        pthread_mutex_lock(&_mutex);
        // 使用while，防止伪唤醒：醒来了，持有锁，实际上不满足判断条件
        // 例如：如果唤醒了多个线程（生产者），第一个线程写满了并退出，第二个线程拿到锁之后没有判断，直接向下执行，此时会再次写入！
        // 此时必须用while二次检查，醒来之后，继续判断队列是否满了，满了继续等待！
        while (IsFull())
        {
            // 生产者等待
            ++_psleep_num;
            std::cout << "生产者进入休眠,_psleep_num:" << _psleep_num << std::endl;
            pthread_cond_wait(&_full_cond, &_mutex);
            --_psleep_num;
            // 什么时候醒？怎么唤醒？
            // 空间满了，唤醒消费者;signal/broad_cast
        }

        // 此时一定有空间，如果伪唤醒，由于while判断，会继续等待！
        _q.push(data);

        if (_csleep_num > 0)
        {
            // 唤醒消费者
            std::cout << "唤醒消费者" << std::endl;
            pthread_cond_signal(&_empty_cond);
        }

        // pthread_cond_signal(&_empty_cond);
        // 醒来之后没有锁，继续申请锁，锁还没有被释放，在锁上挂起等待
        pthread_mutex_unlock(&_mutex);
        // pthread_cond_signal(&_empty_cond);
        // 醒来之后，继续申请锁
    }

    T Pop()
    {
        pthread_mutex_lock(&_mutex);
        while (IsEmpty())
        {
            // 消费者等待
            ++_csleep_num;
            std::cout << "消费者进入休眠,_csleep_num:" << _csleep_num << std::endl;
            pthread_cond_wait(&_empty_cond,&_mutex);
            --_csleep_num;
        }

        // 一定不为空
        T data = std::move(_q.front());
        _q.pop();

        if (_psleep_num > 0)
        {
            // 唤醒生产者
            std::cout << "唤醒生产者" << std::endl;
            pthread_cond_signal(&_full_cond);
            
        }

        pthread_mutex_unlock(&_mutex);
        return data;
    }

    ~BlockQueue()
    {
        pthread_mutex_destroy(&_mutex);
        pthread_cond_destroy(&_full_cond);
        pthread_cond_destroy(&_empty_cond);
    }

private:
    size_t _cap;
    std::queue<T> _q;
    pthread_mutex_t _mutex;
    pthread_cond_t _full_cond;
    pthread_cond_t _empty_cond;

    int _csleep_num, _psleep_num;
};
