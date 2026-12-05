
#include "Socket.hpp"
#include <unistd.h>
Socket::Socket(int fd):
sockfd(fd)
{}


Socket::Socket():
sockfd(-1)
{}

Socket::~Socket()
{
    closeSocket();
}

void Socket::closeSocket(void)
{
    sockfd > 0 ? close(sockfd) : sockfd = -1;
}

int Socket::getFD(void) const
{
    return sockfd;
}
