#include "ft_irc.hpp"
#include "Server.hpp"
#include <stdexcept>

void validateInputs(int port, const std::string &password)
{
    // Added new err messaged for better clarity
    if (port < 1024)
        throw std::out_of_range("Port 0  to 1023 are reserved try 1024 or higher");
    if (port > 65535)
        throw std::out_of_range("Port can not be higher than 65535");

    if (password.empty())
        throw std::invalid_argument("Password cannot be empty");
}
