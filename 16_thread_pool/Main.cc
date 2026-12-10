#include <memory>
#include "ThreadPool.hpp"
#include "Task.hpp"

using namespace LogModule;
using namespace ThreadPoolModule;

int main()
{
    ThreadPool<task_t>::GetInstance();
    // ThreadPool<task_t>* tp = new ThreadPool<task_t>();
    // tp->Start();

    // tp->Stop();

    int cnt = 10;
    while(cnt--)
    {
        ThreadPool<task_t>::GetInstance()->EnQueue(DownLoad);
        sleep(1);
    }

    ThreadPool<task_t>::GetInstance()->Join();


    // Enable_Console_Log_Strategy();

    // LOG(LogLevel::DEBUG) << "hello world" << 3.141;
    // LOG(LogLevel::DEBUG) << "hello world" << 3.142;

    // Enable_File_Log_Strategy();
    // LOG(LogLevel::DEBUG) << "hello world" << 3.143;
    // LOG(LogLevel::DEBUG) << "hello world" << 3.144;

    // std::unique_ptr<LogStrategy> strategy = std::make_unique<ConsoleStrategy>(); // C++14
    // std::unique_ptr<LogStrategy> strategy = std::make_unique<FileLogStrategy>(); // C++14
    // strategy->SyncStrategy("hello log!");
    // logger(LogLevel::DEBUG, "main.cc", 10) << "hello world," << 3.14 << " " << 8899 << "aaaa";
    // logger(LogLevel::DEBUG, "main.cc", 10) << "hello world";
    // logger(LogLevel::DEBUG, "main.cc", 10) << "hello world";
    // logger(LogLevel::DEBUG, "main.cc", 10) << "hello world";
    // logger(LogLevel::DEBUG, "main.cc", 10) << "hello world";
    // logger(LogLevel::DEBUG, "main.cc", 10) << "hello world";
    // logger(LogLevel::DEBUG, "main.cc", 10) << "hello world";
    return 0;
}