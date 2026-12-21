#include "ft_irc.hpp"
#include "Server.hpp"

static int parsePort(const std::string &arg);

int main(int argc, char **argv)
{
    signal(SIGPIPE, SIG_IGN); // Don't crash when a client disconnects.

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
    if (arg.empty())
        throw std::runtime_error("The Port filed can not be empty");

    if (arg.length() > 5)
        throw std::runtime_error("Port must be between 1024 and 65535");

    for (size_t i = 0; i < arg.length(); i++)
        if (arg[i] < '0' || arg[i] > '9')
            throw std::runtime_error("Port must be a number");

    int port = atoi(arg.c_str());
    if (port > 65535)
        throw std::runtime_error("Port must be between 1024 and 65535");

    if (port < 1024)
        throw std::runtime_error("The port " + arg + " is reserved (use 1024 or higher )");

    return port;
}
