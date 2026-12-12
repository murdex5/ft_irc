#include "../headers/Server.hpp"

static bool checkNum(const std::string arg, int &port)
{
    if (arg.empty() == true)
        return false;
    if (arg.length() > 5)
        return false;
    for (size_t i = 0; i < arg.length(); i++)
    {
        if (!(arg[i] >= '0' && arg[i] <= '9'))
            return false;
    }
    port = atoi(arg.c_str());
    if (port > 65535)
        return false;
    if (port >= 0 && port <= 1023)
    {
        std::cout << "Error: The port " << port << " is reserved" << std::endl;
        return false;
    }
    return true;
}

Server::Server(char **argv)
{
    int port = 0;

    if (checkNum(argv[1], port))
        _port = port;
    else
        throw std::runtime_error("Error: Could not initiate the port");
    _passwd = argv[2];
};

Server::Server(const Server &other) : _port(other._port), _passwd(other._passwd) {};

Server &Server::operator=(const Server &other)
{
    if (this != &other)
    {
        _port = other._port;
        _passwd = other._passwd;
    }
    return *this;
}

Server::~Server() {};