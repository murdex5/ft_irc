#ifndef SERVER_HPP
#define SERVER_HPP

#include <stdexcept>
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <string>
#include <cstring>
#include <cstdlib>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <signal.h>
#include <poll.h>
#include <vector>
#include <cstdio>

class Server
{
private:
    unsigned short _port;
    std::string _passwd;
    int _listenFd;
    std::vector<pollfd> _fds;

public:
    Server(char **argv);
    Server(const Server &other);
    Server &operator=(const Server &other);
    ~Server();

    //  Member functions
    void run();

    // Exceptions
    class PollFailedException : public std::exception
    {
    public:
        virtual const char *what(void) const throw();
    };
};

#endif