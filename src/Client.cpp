#include "../include/Client.hpp"

Client::Client() : fd(-1) {}

Client::Client(int clientFd) : fd(clientFd) {}

Client::Client(const Client &other) : fd(other.fd), recvBuffer(other.recvBuffer) {}

Client &Client::operator=(const Client &other)
{
    if (this != &other)
    {
        fd = other.fd;
        recvBuffer = other.recvBuffer;
    }
    return *this;
}

Client::~Client() {}

// Member functions

int Client::getFd() const { return fd; };

std::string &Client::getRecvBuffer() { return recvBuffer; };

const std::string &Client::getRecvBuffer() const { return recvBuffer; };