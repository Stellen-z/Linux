#include <iostream>
#include "UdpServer.hpp"
#include <string>

std::string DefaultHander(const std::string& msg)
{
    std::string ans = "hello, ";
    ans += msg;

    return ans;
}

// ./udpserver port
int main(int argc, char* argv[])
{
    if(argc != 2)
    {
        // std::cout << "UdpServer error : " << "./udpserver ip port" << std::endl;
        std::cout << "UdpServer error : " << "./udpserver port" << std::endl;
        return 1;
    }

    // std::string ip = argv[1];
    uint16_t port = std::stoi(argv[1]);

    Enable_Console_Log_Strategy();


    std::unique_ptr<UdpServer> usvr = std::make_unique<UdpServer>(port,DefaultHander);
    usvr->Init();
    usvr->Start();
    return 0;
}