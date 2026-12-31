#pragma once
#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>

#include "Log.hpp"

const int defaultfd = -1;

using namespace LogModule;

// 省掉ip!

class UdpServer
{
  public:
    UdpServer(const std::string& ip, uint16_t port)
        : _sockfd(defaultfd), _ip(ip), _port(port), _is_running(false)
    {
    }

    ~UdpServer()
    {
    }

    void Init()
    {
        // 1.创建套接字
        _sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (_sockfd == -1)
        {
            LOG(LogLevel::FATAL) << "socket error!";
            exit(1);
        }
        LOG(LogLevel::INFO) << "socket success!, sockfd: " << _sockfd;

        // 2.绑定socket,ip,port

        // ip和port发送到网络
        struct sockaddr_in local;
        local.sin_family = AF_INET;
        // 本地格式转成网络序列
        local.sin_port = htons(_port);
        // IP -> 4字节 -> 网络序列  in_addr_t inet_addr(const char *cp);
        local.sin_addr.s_addr = inet_addr(_ip.c_str());

        int n = bind(_sockfd, (struct sockaddr*)&local, sizeof(local));
        if (n < 0)
        {
            LOG(LogLevel::FATAL) << "bind error!";
            exit(2);
        }
        LOG(LogLevel::INFO) << "bind success!, sockfd: " << _sockfd;
    }

    void Start()
    {
        _is_running = true;
        while (_is_running)
        {
            // 1.接收信息
            // ssize_t recvfrom(int sockfd, void buf[restrict.len], size_t len, int flags,
            //                  struct sockaddr* _Nullable restrict src_addr, socklen_t* _Nullable restrict addrlen);

            // client套接字
            char buffer[1024];
            struct sockaddr_in peer;
            socklen_t addrlen = sizeof(peer);
            ssize_t recv = recvfrom(_sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&peer, &addrlen);
            if (recv > 0)
            {
                // 成功收到信息
                buffer[recv] = 0;
                LOG(LogLevel::INFO) << "buffer: " << buffer;

                // 2.发送信息
                //ssize_t sendto(int sockfd, const void buf[.len], size_t len, int flags,
                //               const struct sockaddr *dest_addr, socklen_t addrlen);
            
                std::string echo_msg = "client say: ";
                echo_msg += buffer;

                ssize_t send = sendto(_sockfd,echo_msg.c_str(),echo_msg.size(),0,(struct sockaddr*)&peer,addrlen);
            }
        }  
    }

  private:
    int _sockfd;
    uint16_t _port;
    std::string _ip;
    bool _is_running;
};