#include "../headers/Server.hpp"

static bool errMessage(const std::string msg, bool value)
{
    std::cout << msg << std::endl;
    return value;
}

static bool checkNum(const std::string arg, int &port)
{
    if (arg.empty() == true)
        return errMessage("Error: The Port field can not be empty", false);
    if (arg.length() > 5)
        return errMessage("Error: A port  can't be higher than five characters", false);
    for (size_t i = 0; i < arg.length(); i++)
    {
        if (!(arg[i] >= '0' && arg[i] <= '9'))
            return errMessage("Error: The port shold be a number", false);
    }
    port = atoi(arg.c_str());
    if (port > 65535)
        return errMessage("Error: A port number can't be higher than 65535", false);
    if (port >= 0 && port <= 1023)
    {
        std::cout << "Error: The port " << port << " is reserved" << std::endl;
        return false;
    }
    return true;
}

static bool checkPasswd(const std::string arg)
{
    if (arg.empty() == true)
    {
        std::cout << "Error: Password cannot be empty" << std::endl;
        return false;
    }
    return true;
}

Server::Server(char **argv)
{
    int port = 0;
    sockaddr_in addr;
    int opt = 1;

    // input validations
    if (checkNum(argv[1], port) && checkPasswd(argv[2]))
    {
        _port = port;
        _passwd = argv[2];
    }
    else
        throw std::runtime_error("Error: Could not initiate the Server");

    _listenFd = socket(AF_INET, SOCK_STREAM, 0);
    if (_listenFd == -1)
        throw std::runtime_error("Error: Can't create a socket! Quiting.");

    if (setsockopt(_listenFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
    {
        close(_listenFd);
        throw std::runtime_error("Error: Could not set socket! Quiting.");
    }

    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(_port);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(_listenFd, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) == -1)
    {
        close(_listenFd);
        throw std::runtime_error("Error: Could not bind the server! Quiting.");
    }

    if (fcntl(_listenFd, F_SETFL, O_NONBLOCK) == -1)
    {
        close(_listenFd);
        throw std::runtime_error("Error: Could not set Non blocking mode! Quiting.");
    }

    if (listen(_listenFd, SOMAXCONN) == -1)
    {
        close(_listenFd);
        throw std::runtime_error("Error: Could not listen on socket! Quitting.");
    }
    // This comes in the end. liket as the last line of this constructor
    std::cout << "Success: The Server initiated with the port " << port << std::endl;
}

Server::Server(const Server &other) : _port(other._port), _passwd(other._passwd), _listenFd(other._listenFd) {};

Server &Server::operator=(const Server &other)
{
    if (this != &other)
    {
        _port = other._port;
        _passwd = other._passwd;
        _listenFd = other._listenFd;
    }
    return *this;
}

Server::~Server()
{
    close(_listenFd);
};