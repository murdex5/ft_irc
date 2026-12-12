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

class Server
{
private:
    unsigned short _port;
    std::string _passwd;
    int _listenFd;

public:
    Server(char **argv);
    Server(const Server &other);
    Server &operator=(const Server &other);
    ~Server();

    //  Member functions
};

#endif