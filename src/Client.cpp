#include "Client.hpp"

Client::Client() : _fd(-1), _authenticated(false) {}

Client::Client(int clientFd) : _fd(clientFd), _authenticated(false) {}

Client::Client(const Client &other)
    : _fd(other._fd), _authenticated(other._authenticated), _recvBuffer(other._recvBuffer), _sendBuffer(other._sendBuffer) {}

Client &Client::operator=(const Client &other)
{
    if (this != &other)
    {
        _fd = other._fd;
        _authenticated = other._authenticated;
        _recvBuffer = other._recvBuffer;
        _sendBuffer = other._sendBuffer;
    }
    return *this;
}

Client::~Client() {}

int Client::getFd() const
{
    return this->_fd;
}

size_t Client::recvSize() const { return this->_recvBuffer.size(); }

void Client::appendData(const std::string &data)
{
    _recvBuffer += data;
}

bool Client::extractLine(std::string &line)
{
    std::string::size_type pos = _recvBuffer.find('\n');

    if (pos == std::string::npos)
        return false;
    line = _recvBuffer.substr(0, pos);
    if (!line.empty() && line[line.size() - 1] == '\r')
        line.erase(line.size() - 1);
    _recvBuffer.erase(0, pos + 1);
    return true;
}

void Client::consumeSent(size_t bytesSent)
{
    // Dont need to check much here if the byhtesSent is bigger than the _sendBuffer it removed everything up to the end of the string
    _sendBuffer.erase(0, bytesSent);
}

bool Client::hasPendingData() const // a helper for server
{
    return (!_sendBuffer.empty());
}

bool Client::isAuthenticated() const { return this->_authenticated; }

void Client::setAuthenticated(bool value)
{
    this->_authenticated = value;
}

const std::string &Client::getSendBuffer() const { return this->_sendBuffer; }

void Client::queueReply(const std::string &text)
{
    this->_sendBuffer += text + "\r\n";
}
