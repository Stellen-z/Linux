#include "Log.hpp"
#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <strings.h>
#include <sys/socket.h>
#include <sys/types.h>

using namespace LogModule;

// ./udpclient server_ip server_port
int main(int argc, char* argv[])
{

    if (argc != 3)
    {
        std::cout << "UdpClient error : " << "./udpclient ip port" << std::endl;
        return 2;
    }

    Enable_Console_Log_Strategy();

    std::string server_ip = argv[1];
    uint16_t server_port = std::stoi(argv[2]);

    // 1.创建socket
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1)
    {
        std::cout << "create socket error!" << std::endl;
        return 1;
    }

    // 2.无需显式bind,填写服务器信息
    struct sockaddr_in server;
    bzero(&server, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(server_port);
    server.sin_addr.s_addr = inet_addr(server_ip.c_str());

    // 3.发送信息
    while (true)
    {
        std::string input;
        std::cout << "Please Enter#: ";
        std::getline(std::cin, input);

        ssize_t send = sendto(sockfd, input.c_str(), input.size(), 0, (struct sockaddr*)&server, sizeof(server));
        if (send != -1)
        {
            // 接收信息
            char buffer[1024];
            struct sockaddr peer;
            socklen_t peer_len = sizeof(peer);
            
            ssize_t recv = recvfrom(sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&peer, &peer_len);
            if (recv > 0)
            {
                buffer[recv] = 0;
                std::cout << buffer << std::endl;
            }
        }
    }

    return 0;
}