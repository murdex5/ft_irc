#ifndef CLIENT_HPP
#define CLIENT_HPP

#include "ft_irc.hpp"

class Client
{
private:
    int _fd;
    bool _authenticated;
    std::string _recvBuffer;
    std::string _sendBuffer;

public:
    Client();
    Client(int clientFd);
    Client(const Client &other);
    Client &operator=(const Client &other);
    ~Client();

    int getFd() const;
    bool isAuthenticated() const;
    void setAuthenticated(bool value);

    // Incoming data buffer (recv)
    void appendData(const std::string &data);
    bool extractLine(std::string &line);
    size_t recvSize() const;

    // Outgoing data buffer (send)
    void queueReply(const std::string &text);
    void consumeSent(size_t bytesSent);
    bool hasPendingData() const;
    const std::string &getSendBuffer() const;
};

#endif