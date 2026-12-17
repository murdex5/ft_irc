#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "ft_irc.hpp"
#include <poll.h>
#include <map>
class Client
{
private:
    int fd;
    std::string recvBuffer;

public:
    Client();
    Client(int clientFd);
    Client(const Client &other);
    Client &operator=(const Client &other);
    ~Client();

    int getFd() const;
    std::string &getRecvBuffer();
    const std::string &getRecvBuffer() const;
};

#endif