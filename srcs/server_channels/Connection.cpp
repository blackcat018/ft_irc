#include <unistd.h>
#include <sys/types.h>          /* See NOTES */
#include <sys/socket.h>
#include <sys/fcntl.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "Connection.hpp"
#include "Logger.hpp"

Connection::Connection(int fd):
sfd(fd),
cfd(-1),
clientHostName("")
{}



Connection::~Connection(){}



bool Connection::acceptConnection(void)
{
    struct sockaddr_in  metadata;
    socklen_t           metalength = sizeof(metadata);
    cfd = accept(sfd, (struct sockaddr *)&metadata, &metalength);
    if (cfd < 0)
        return false;
    if (fcntl(cfd, F_SETFL, O_NONBLOCK) < 0) // FLAG SOCKET AS NONBLOCKING .
    {
        destroyConnection();
        return false;
    }
    clientHostName = inet_ntoa(metadata.sin_addr); // RETRIVE CLIENT ADDRESS
    return true;
}


bool Connection::destroyConnection(void)
{
    if (cfd > 0)
        close(cfd);
    return true;
}


int Connection::getCFD(void) const
{
    return cfd;
}


const std::string& Connection::getClientHostName(void) const
{
    return clientHostName;
}

