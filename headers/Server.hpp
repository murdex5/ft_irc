#ifndef SERVER_HPP
#define SERVER_HPP

#include <stdexcept>
#include <iostream>
#include <sys/types.h>
#ifdef _WIN32
#include <winsock2.h> // Temp fix for my  vscode i will prob remove this before eval
#else
#include <sys/socket.h>
#endif
#include <string>
#include <cstdlib>

class Server
{
private:
    unsigned short _port;
    std::string _passwd;

public:
    Server(char **argv);
    Server(const Server &other);
    Server &operator=(const Server &other);
    ~Server();
};

#endif