#include "../include/ft_irc.hpp"
#include "../include/Client.hpp"

int main()
{
	Client c(4);
	c.queueReply("hello");
	std::cout << c.getSendBuffer().size() << std::endl;

	return 0;
}
