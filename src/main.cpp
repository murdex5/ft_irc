#include "ft_irc.hpp"
#include "Server.hpp"

static int parsePort(const std::string &arg);

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " <port> <password>" << std::endl;
        return 1;
    }

    try
    {
        int port = parsePort(argv[1]);
        std::string password(argv[2]);

        validateInputs(port, password);

        Server server(port, password);
        server.init();

        server.run();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

static int parsePort(const std::string &arg)
{
    std::istringstream iss(arg);
    int port;
    char leftover;

    if (!(iss >> port) || (iss >> leftover))
        throw std::invalid_argument("Port must be a valid number");
    return port;
}
