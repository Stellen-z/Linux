#include "ThreadTemplate.hpp"
#include <unistd.h>

// 我们可以传递对象吗？？？
class ThreadData
{
public:
    pthread_t tid;
    std::string name;
};

void Count(ThreadData td)
{
    while (true)
    {
        std::cout << "我是一个新线程" << std::endl;
        sleep(1);
    }
}

using namespace lzh;

int main()
{
    Thread<ThreadData> t(Count, ThreadData());

    t.Start();
    // t.Detach();
    sleep(5);

    t.Stop();
    sleep(5);

    t.Join();

    return 0;
}