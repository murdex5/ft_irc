#ifndef SERVER_HPP
#define SERVER_HPP

#include "ft_irc.hpp"
#include "Client.hpp"
class Server
{
private:
    int _port;
    std::string _password;
    int _server_fd;
    std::vector<struct pollfd> _fds;
    std::map<int, Client> _clients;

    void handlePing(int fd, const std::string &parameter);
    void handlePass(int fd, const std::string &parameter);

public:
    Server();
    Server(int port, const std::string &password);
    Server(const Server &other);
    Server &operator=(const Server &other);
    ~Server();

    void init();
    void run();
    int getFd() const;

    void acceptNewClient();
    void disconnectClient(size_t index);
    bool handleClientData(size_t index);
    bool sendClientData(size_t index);
    void processLine(int fd, const std::string &line);
};

#endif
