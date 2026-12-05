#include <iostream>
#include "RingQueue.hpp"
#include <unistd.h>

struct TheadData
{
    RingQueue<int>* rq;
    std::string _name;
};

void* consumer(void* args)
{
    TheadData* td = static_cast<TheadData*>(args);
    int key = 0;
    while (true)
    {
        sleep(1);
        td->rq->Pop(key);
        std::cout << "消费了一个任务：" << key << std::endl;
    }
}

void* productor(void* args)
{
    TheadData* td = static_cast<TheadData*>(args);
    int data = 1;
    while (true)
    {
        std::cout << "生产一个任务：" << data++ << std::endl;
        td->rq->EnQueue(data);
    }
}

int main()
{
    // 申请阻塞队列
    RingQueue<int>* rq = new RingQueue<int>();

    pthread_t c[2], p[3];

    TheadData* td = new TheadData();
    td->_name = "cthread-1";
    td->rq = rq;
    pthread_create(c, nullptr, consumer, td);

    TheadData* td2 = new TheadData();
    td2->_name = "cthread-2";
    td2->rq = rq;
    pthread_create(c + 1, nullptr, consumer, td2);

    TheadData* td3 = new TheadData();
    td3->_name = "pthread-3";
    td3->rq = rq;
    pthread_create(p, nullptr, productor, td3);

    TheadData* td4 = new TheadData();
    td4->_name = "pthread-4";
    td4->rq = rq;
    pthread_create(p + 1, nullptr, productor, td4);

    TheadData* td5 = new TheadData();
    td5->_name = "pthread-5";
    td5->rq = rq;
    pthread_create(p + 2, nullptr, productor, td5);

    pthread_join(c[0], nullptr);
    pthread_join(c[1], nullptr);
    pthread_join(p[0], nullptr);
    pthread_join(p[1], nullptr);
    pthread_join(p[2], nullptr);


    return 0;
}