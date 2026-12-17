#include "ft_irc.hpp"
#include "Server.hpp"
#include <cerrno>

Server::Server() : _port(0), _password(""), _server_fd(-1) {}

Server::Server(int port, const std::string &password)
    : _port(port), _password(password), _server_fd(-1)
{
    std::cout << "Server created for port: " << _port << std::endl;
}

Server::Server(const Server &other)
    : _port(other._port), _password(other._password), _server_fd(other._server_fd) {}

Server &Server::operator=(const Server &other)
{
    if (this != &other)
    {
        _port = other._port;
        _password = other._password;
        _server_fd = other._server_fd;
    }
    return *this;
}

Server::~Server()
{
    for (size_t i = 0; i < _clients.size(); ++i)
    {
        if (_clients[i] != -1)
            close(_clients[i]);
    }
    _clients.clear();
    _fds.clear();

    if (_server_fd != -1)
    {
        std::cout << "Closing socket: " << _server_fd << std::endl;
        close(_server_fd);
        _server_fd = -1;
    }
}

void Server::init()
{
    _server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_server_fd == -1)
        throw std::runtime_error(std::string("socket() failed: ") + std::strerror(errno));

    int opt = 1;
    if (setsockopt(_server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
        throw std::runtime_error(std::string("setsockopt() failed: ") + std::strerror(errno));

    if (fcntl(_server_fd, F_SETFL, O_NONBLOCK) == -1)
        throw std::runtime_error(std::string("fcntl() failed: ") + std::strerror(errno));

    sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(_port);

    if (bind(_server_fd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) == -1)
        throw std::runtime_error(std::string("bind() failed: ") + std::strerror(errno));

    if (listen(_server_fd, SOMAXCONN) == -1)
        throw std::runtime_error(std::string("listen() failed: ") + std::strerror(errno));

    std::cout << "Server listening on port " << _port << " (fd: " << _server_fd << ")" << std::endl;
}

void Server::run()
{
    if (_server_fd == -1)
        throw std::runtime_error("Server not initialized");

    struct pollfd listener;
    listener.fd = _server_fd;
    listener.events = POLLIN;
    listener.revents = 0;
    _fds.push_back(listener);

    while (true)
    {
        std::cout << "Waiting for a client..." << std::endl;
        int result = poll(&_fds[0], _fds.size(), -1);
        if (result < 0)
        {
            if (errno == EINTR)
                continue;
            throw std::runtime_error(std::string("poll() failed: ") + std::strerror(errno));
        }

        if (_fds[0].revents & POLLIN)
            acceptNewClient();

        for (size_t i = 1; i < _fds.size(); ++i)
        {
            if (_fds[i].revents & (POLLIN | POLLHUP | POLLERR))
            {
                if (!handleClientData(i))
                {
                    disconnectClient(i);
                    --i;
                }
            }
        }
    }
}

void Server::acceptNewClient()
{
    int client_fd = accept(_server_fd, NULL, NULL);
    if (client_fd == -1)
        return;

    if (fcntl(client_fd, F_SETFL, O_NONBLOCK) == -1)
    {
        std::cerr << "Error: fcntl() failed: " << std::strerror(errno) << std::endl;
        close(client_fd);
        return;
    }

    struct pollfd p;
    p.fd = client_fd;
    p.events = POLLIN;
    p.revents = 0;

    _fds.push_back(p);
    _clients.push_back(client_fd);

    std::cout << "Client fd: " << client_fd
              << " | Clients connected: " << _clients.size() << std::endl;
}

bool Server::handleClientData(size_t index)
{
    char buffer[512];
    int fd = _fds[index].fd;
    ssize_t bytes = recv(fd, buffer, sizeof(buffer), 0);

    if (bytes > 0)
    {
        std::cout << "fd " << fd << " sent: " << std::string(buffer, bytes);
        return true;
    }

    return false;
}

void Server::disconnectClient(size_t index)
{
    int fd = _fds[index].fd;
    std::cout << "fd " << fd << " disconnected" << std::endl;
    close(fd);

    _fds.erase(_fds.begin() + index);

    std::vector<int>::iterator it = std::find(_clients.begin(), _clients.end(), fd);
    if (it != _clients.end())
        _clients.erase(it);
}

int Server::getFd() const
{
    return _server_fd;
}
