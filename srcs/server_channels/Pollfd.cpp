#include "Pollfd.hpp"



Pollfd::Pollfd(int fd, short events, short revents)
{
    pfd.fd = fd;
    pfd.events = events;
    pfd.revents = revents;
}



Pollfd::Pollfd(int fd)
{
    pfd.fd = fd;
    pfd.events = POLLIN;
    pfd.revents = 0;
}


Pollfd::Pollfd(const Pollfd& copy):
pfd(copy.pfd)
{}



Pollfd& Pollfd::operator=(const Pollfd& other)
{
    if (this != &other)
    {
        this->pfd = other.pfd;
    }
    return (*this);
}



Pollfd::~Pollfd(){}



struct pollfd Pollfd::create(int fd)
{
    struct pollfd data;
    data.fd = fd;
    data.events = POLLIN;
    data.revents = 0;
    return data;
}

struct pollfd Pollfd::create(int fd, short events, short revents)
{
    struct pollfd data;
    data.fd = fd;
    data.events = events;
    data.revents = revents;
    return data;
}


int Pollfd::getPollFD(void) const
{
    return pfd.fd;
}

short Pollfd::getPollEvents(void) const
{
    return pfd.events;
}

short Pollfd::getPollRevents(void) const
{
    return pfd.revents;
}

bool Pollfd::events_triggered(short mask) const
{
    return pfd.revents & mask;
}


bool Pollfd::hasEvent(void) const
{
    return pfd.revents != 0;
}
