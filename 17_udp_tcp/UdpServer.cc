#include <iostream>
#include "UdpServer.hpp"
#include <string>

// ./udpserver ip port
int main(int argc, char* argv[])
{
    if(argc != 3)
    {
        std::cout << "UdpServer error : " << "./udpserver ip port" << std::endl;
        return 1;
    }

    std::string ip = argv[1];
    uint16_t port = std::stoi(argv[2]);

    Enable_Console_Log_Strategy();


    std::unique_ptr<UdpServer> usvr = std::make_unique<UdpServer>(ip,port);
    usvr->Init();
    usvr->Start();
    return 0;
}