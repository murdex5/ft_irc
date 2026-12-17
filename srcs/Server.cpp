#include "../headers/Server.hpp"

static int parsePort(const std::string &arg)
{
    if (arg.empty() == true)
        throw std::runtime_error("The Port field can not be empty");
    if (arg.length() > 5)
        throw std::runtime_error("Port must be between 1024 and 65535");
    for (size_t i = 0; i < arg.length(); i++)
        if (arg[i] < '0' || arg[i] > '9')
            throw std::runtime_error("Port must be a number");
    int port = atoi(arg.c_str());
    if (port > 65535)
        throw std::runtime_error("Port number can't be higher than 65535");
    if (port < 1024)
        throw std::runtime_error("The port " + arg + " is reserved (use 1024 or higher)");
    return port;
}

static void checkPasswd(const std::string &arg)
{
    if (arg.empty())
        throw std::runtime_error("Password cannot be empty");
}

Server::Server(char **argv)
{
    sockaddr_in addr;
    int opt = 1;
    pollfd p;

    // input validations
    _port = parsePort(argv[1]);
    checkPasswd(argv[2]);
    _passwd = argv[2];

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
        throw std::runtime_error("Error: Could not bind! Quiting.");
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
    p.fd = _listenFd;
    p.events = POLLIN;
    p.revents = 0;
    _fds.push_back(p);
    // This comes in the end. liket as the last line of this constructor
    // std::cout << "Success: The Server initiated with the port " << _port << std::endl;
}

Server::Server(const Server &other) : _port(other._port), _passwd(other._passwd), _listenFd(other._listenFd), _fds(other._fds) {};

Server &Server::operator=(const Server &other)
{
    if (this != &other)
    {
        _port = other._port;
        _passwd = other._passwd;
        _listenFd = other._listenFd;
        _fds = other._fds;
    }
    return *this;
}

Server::~Server()
{
    for (size_t i = 0; i < _fds.size(); ++i)
    {
        if (_fds[i].fd >= 0)
        {
            close(_fds[i].fd);
            _fds[i].fd = -1;
        }
    }
    if (_listenFd >= 0)
    {
        close(_listenFd);
        _listenFd = -1;
    }
}

// Member functions

void Server::run()
{
    std::cout << "The Server is running on the port: " << _port << std::endl;
    while (true)
    {
        if (_fds.empty())
            throw PollFailedException();
        int ready = poll(&_fds[0], _fds.size(), -1);
        if (ready < 0)
            throw PollFailedException();
        if (ready == 0)
            continue;
        for (size_t i = 0; i < _fds.size(); ++i)
        {
            if (_fds[i].revents == 0)
                continue;

            if (_fds[i].fd == _listenFd && (_fds[i].revents && POLLIN))
            {
                // accespts new clients
            }
            else if (_fds[i].revents & (POLLIN | POLLHUP | POLLERR | POLLNVAL))
            {
                // Read client data, handle disconnect/error, or close fd
            }
        }
    }
};

// Exceptions

char const *Server::PollFailedException::what(void) const throw()
{
    return ("Poll Failed to initialize");
}