#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "ft_irc.hpp"
#include <poll.h>
#include <map>
class Client
{
private:
    int _fd;
    std::string _buffer;

public:
    Client();
    Client(int clientFd);
    Client(const Client &other);
    Client &operator=(const Client &other);
    ~Client();

    int getFd() const;
    void appendData(const std::string &data);
    bool extractLine(std::string &line);
};

#endif