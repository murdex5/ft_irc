#ifndef SERVER_HPP
#define SERVER_HPP

#include "ft_irc.hpp"

class Server
{
private:
    int _port;
    std::string _password;
    int _server_fd;
    std::vector<int> _clients;
    std::vector<struct pollfd> _fds;

public:
    Server();
    Server(int port, const std::string &password);
    Server(const Server &other);
    Server &operator=(const Server &other);
    ~Server();

    void init();
    void run();

    void acceptNewClient();
    void disconnectClient(size_t index);
    bool handleClientData(size_t index);
    int getFd() const;
};

#endif
