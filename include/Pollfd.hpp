#ifndef POLLFDS_HPP
#define POLLFDS_HPP

#include <poll.h>
#include <unistd.h>


class Pollfd
{
    private:
        struct pollfd pfd; 
    public:
        Pollfd(int fd, short events, short revents);
        Pollfd(int fd);
        Pollfd(const Pollfd&);
        Pollfd& operator=(const Pollfd&);
        ~Pollfd();
        static struct pollfd   create(int fd);
        static struct pollfd   create(int fd, short, short);
        int             getPollFD(void) const;
        short           getPollEvents(void) const;
        short           getPollRevents(void) const;
        bool            hasEvent(void) const;
        bool            events_triggered(short mask) const;

};

#endif // POLLFDS_HPP


