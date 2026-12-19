#include "Client.hpp"

Client::Client() : _fd(-1) {}

Client::Client(int clientFd) : _fd(clientFd) {}

Client::Client(const Client &other)
    : _fd(other._fd), _buffer(other._buffer) {}

Client &Client::operator=(const Client &other)
{
    if (this != &other)
    {
        _fd = other._fd;
        _buffer = other._buffer;
    }
    return *this;
}

Client::~Client() {}

int Client::getFd() const
{
    return this->_fd;
}

void Client::appendData(const std::string &data)
{
    _buffer += data;
}

bool Client::extractLine(std::string &line)
{
    std::string::size_type pos = _buffer.find('\n');

    if (pos == std::string::npos)
        return false;
    line = _buffer.substr(0, pos);
    if (!line.empty() && line[line.size() - 1] == '\r')
        line.erase(line.size() - 1);
    _buffer.erase(0, pos + 1);
    return true;
}
