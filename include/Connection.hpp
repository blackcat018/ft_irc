#ifndef CONNECTION_HPP
#define CONNECTION_HPP

#include <string>

class Connection
{
    private:
        int sfd;
        int cfd;
        std::string clientHostName;
        Connection(const Connection&);
        Connection& operator=(const Connection&);
    public:
        Connection(int fd);
        ~Connection();
        bool                acceptConnection(void);
        bool                destroyConnection(void);
        int                 getCFD(void) const;
        const std::string&   getClientHostName(void) const;
};

#endif // CONNECTION_HPP

