#include <stdexcept>
#include <iostream>

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        std::cout << "Error: Required two arguments" << std::endl;
        std::cout << "Usage: ./ircserv <port> <password>" << std::endl;
        return 1;
    }
    std::cout << argv[1] << std::endl;
    return 0;
}