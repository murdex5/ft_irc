#ifndef FT_IRC_HPP
#define FT_IRC_HPP

// C++ standard library
#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <map>
#include <stdexcept>
#include <cstring>
#include <cerrno>
#include <cstdlib>

// System / network
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <csignal>

// ==================================================
//  Utilities
// ==================================================

void validateInputs(int port, const std::string &password);

#endif
