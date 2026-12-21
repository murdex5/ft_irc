#include "../include/ft_irc.hpp"
#include "../include/Server.hpp"
#include "../include/Client.hpp"

// int main()
// {
// 	Client c(4);
// 	c.queueReply("hello");
// 	std::cout << c.getSendBuffer().size() << std::endl;

// 	std::string::erase(0, "helllop");
// 	return 0;
// }

#include <iostream>
#include <string>

int main()
{
	Client c(4);
	std::cout << c.isAuthenticated() << std::endl;
	c.setAuthenticated(true);
	std::cout << c.isAuthenticated() << std::endl;

	return 0;
}