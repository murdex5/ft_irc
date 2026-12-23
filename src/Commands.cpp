#include "Server.hpp"

#include "Server.hpp"

void Server::handlePing(int fd, const std::string &parameter)
{
    _clients[fd].queueReply("PONG " + parameter);
}

void Server::handlePass(int fd, const std::string &parameter)
{
    Client &client = _clients[fd];

    if (parameter.empty())
        client.queueReply(":ircserv 461 PASS :Not enough parameters");
    else if (parameter == _password)
    {
        client.setAuthenticated(true);
        std::cout << "fd " << fd << " authenticated" << std::endl;
    }
    else
        client.queueReply(":ircserv 464 * :Password incorrect");
}
