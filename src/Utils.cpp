#include "ft_irc.hpp"
#include "Server.hpp"
#include <stdexcept>

void validateInputs(int port, const std::string &password)
{
    if (port < 1024 || port > 65535)
        throw std::out_of_range("Port must be between 1024 and 65535");

    if (password.empty())
        throw std::invalid_argument("Password cannot be empty");
}
