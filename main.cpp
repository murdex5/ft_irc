#include <stdexcept>
#include <iostream>
#include "./headers/Server.hpp"

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        std::cout << "Error: Required two arguments" << std::endl;
        std::cout << "Usage: ./ircserv <port> <password>" << std::endl;
        return 1;
    }

    try
    {
        Server serv(argv);
        serv.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << '\n';
        // std::cout << "Usage: ./ircserv <port> <password>" << std::endl;
        return 1;
    }

    return 0;
}