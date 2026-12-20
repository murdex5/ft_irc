// #include "../include/ft_irc.hpp"
// #include "../include/Client.hpp"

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
	std::string s = "HELLO\r\n";
	std::cout << "before: length " << s.size() << std::endl;

	s.erase(0, 3);
	std::cout << "after erase(0, 3): length " << s.size() << std::endl;

	s.erase(0, 100);
	std::cout << "after erase(0, 100): length " << s.size() << std::endl;

	return 0;
}