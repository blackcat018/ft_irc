#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <string>

class Socket
{
    private:
        int     sockfd;
        Socket(const std::string& port);
        Socket& operator=(const Socket&);
        public:
        Socket(int fd);
        Socket();
        ~Socket();
        void    closeSocket(void);
        int     getFD(void) const;
};


#endif // SOCKET_HPP

