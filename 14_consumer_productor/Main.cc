#include <iostream>
#include "BlockQueue.hpp"
#include <unistd.h>
#include "Task.hpp"


void* consumer(void* args)
{
    BlockQueue<task_t>* bq = static_cast<BlockQueue<task_t> *>(args);

    while (true)
    {
        sleep(5);
        // 1. 消费任务
        task_t t = bq->Pop();

        // 2. 处理任务
        t();
        std::cout << "消费了一个任务：" << std::endl;
    }
}

void* productor(void* args)
{
    BlockQueue<task_t>* bq = static_cast<BlockQueue<task_t> *>(args);
    while (true)
    {
        // 1. 获得任务
        std::cout << "生产了一个任务: " << std::endl;

        // 2. 生产任务
        bq->EnQueue(DownLoad);
    }
}

int main()
{
    // 申请阻塞队列
    BlockQueue<task_t>* bq = new BlockQueue<task_t>();

    // 构建生产和消费者
    pthread_t c[2], p[3];

    sleep(2);
    pthread_create(c, nullptr, consumer, bq);
    pthread_create(c + 1, nullptr, consumer, bq);
    pthread_create(p, nullptr, productor, bq);
    pthread_create(p + 1, nullptr, productor, bq);
    pthread_create(p + 2, nullptr, productor, bq);

    pthread_join(c[0], nullptr);
    pthread_join(c[1], nullptr);
    pthread_join(p[0], nullptr);
    pthread_join(p[1], nullptr);
    pthread_join(p[2], nullptr);

    return 0;
}

// void* consumer(void* args)
// {
//     BlockQueue<Task>* bq = static_cast<BlockQueue<Task>*>(args);
//     while (true)
//     {
//         sleep(1);

//         // 1.获得任务
//         Task t = bq->Pop();
//         // 2.处理任务
//         t.Execute();
//         std::cout << "消费了一个任务: " << t.X() << "+" << t.Y() << "=" << t.Result() << std::endl;
//     }

//     return nullptr;
// }


// void* productor(void* args)
// {
//     BlockQueue<Task>* bq = static_cast<BlockQueue<Task>*>(args);
//     int x = 1;
//     int y = 1;
//     while (true)
//     {
//         // 1.获得任务
//         std::cout << "生产了一个任务: " << x << "+" << y << "=?" << std::endl;

//         // 2.生产任务
//         bq->EnQueue(Task(x, y));
//         ++x, ++y;
//     }
//     return nullptr;

// }

// int main()
// {
//     // 创建阻塞队列
//     BlockQueue<Task>* bq = new BlockQueue<Task>();

//     pthread_t c, p;

//     sleep(2);
//     pthread_create(&c, nullptr, consumer, bq);
//     pthread_create(&p, nullptr, productor, bq);

//     pthread_join(c, nullptr);
//     pthread_join(p, nullptr);

//     return 0;
// }


// void* consumer(void* args)
// {
//     BlockQueue<pthread_t>* bq = static_cast<BlockQueue<pthread_t>*>(args);
//     while (true)
//     {
//         sleep(1);
//         pthread_t con = bq->Pop();
//         std::cout << "消费了一个任务" << std::endl;
//     }

// }

// void* productor(void* args)
// {
//     BlockQueue<pthread_t>* bq = static_cast<BlockQueue<pthread_t>*>(args);
//     while (true)
//     {
//         pthread_t tid;
//         bq->EnQueue(tid);
//         std::cout << "生产了一个任务" << std::endl;
//     }
// }

// int main()
// {
//     // 创建阻塞队列
//     BlockQueue<pthread_t>* bq = new BlockQueue<pthread_t>();

//     pthread_t c, p;

//     // sleep(2);
//     pthread_create(&c, nullptr, consumer, bq);
//     pthread_create(&p, nullptr, productor, bq);

//     pthread_join(c, nullptr);
//     pthread_join(p, nullptr);

//     return 0;
// }