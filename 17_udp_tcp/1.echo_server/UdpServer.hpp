#pragma once
#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <functional>

#include "Log.hpp"

const int defaultfd = -1;

using namespace LogModule;
using func_t = std::function<std::string(const std::string&)>; 


class UdpServer
{
  public:
    UdpServer(uint16_t port,func_t func)
        : _sockfd(defaultfd),_port(port), _is_running(false),_func(func)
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
        LOG(LogLevel::INFO) << "socket success, sockfd: " << _sockfd;

        // 2.绑定socket,ip,port

        // ip和port发送到网络
        struct sockaddr_in local;
        local.sin_family = AF_INET;
        // 本地格式转成网络序列
        local.sin_port = htons(_port);
        // IP -> 4字节 -> 网络序列  in_addr_t inet_addr(const char *cp);
        // local.sin_addr.s_addr = inet_addr(_ip.c_str());
        local.sin_addr.s_addr = INADDR_ANY;

        int n = bind(_sockfd, (struct sockaddr*)&local, sizeof(local));
        if (n < 0)
        {
            LOG(LogLevel::FATAL) << "bind error! errno=" << errno 
                         << " (" << strerror(errno) << ")";
            exit(2);
        }
        LOG(LogLevel::INFO) << "bind success, sockfd: " << _sockfd;
    }

    void Start()
    {
        _is_running = true;
        while (_is_running)
        {
            // 1.接收信息
            // ssize_t recvfrom(int sockfd, void buf[restrict.len], size_t len, int flags,
            //                  struct sockaddr* _Nullable restrict src_addr, socklen_t* _Nullable restrict addrlen);

            // 包含client套接字
            char buffer[1024];
            struct sockaddr_in peer;
            socklen_t addrlen = sizeof(peer);
            ssize_t recv = recvfrom(_sockfd, buffer, sizeof(buffer) - 1, 0, (struct sockaddr*)&peer, &addrlen);
            if (recv > 0)
            {
                // 成功收到信息
                buffer[recv] = 0;

                // 网络上获取的ip和端口
                int peer_port = ntohs(peer.sin_port);
                std::string peer_ip = inet_ntoa(peer.sin_addr); // 4字节风格转成点分十进制

                LOG(LogLevel::INFO) << " [" << peer_ip << ":" << peer_port << "]#: " << buffer;

                // 2.发送信息
                //ssize_t sendto(int sockfd, const void buf[.len], size_t len, int flags,
                //               const struct sockaddr *dest_addr, socklen_t addrlen);
                
                // 处理消息
                std::string res = _func(buffer);
                std::string echo_msg = "server say: ";
                echo_msg += buffer;

                ssize_t send = sendto(_sockfd,echo_msg.c_str(),echo_msg.size(),0,(struct sockaddr*)&peer,addrlen);
            }
        }  
    }

  private:
    int _sockfd;
    uint16_t _port;
    // std::string _ip;
    bool _is_running;

    func_t _func;
};