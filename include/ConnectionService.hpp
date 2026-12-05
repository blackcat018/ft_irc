#ifndef CONNECTIONSERVICE_HPP
#define CONNECTIONSERVICE_HPP


#include <map>
#include <cstddef>
#include "Connection.hpp"

class Socket;

class ConnectionService
{
    private:
        std::map<std::size_t , Socket * > connections;
        ConnectionService(const ConnectionService&);
        ConnectionService& operator=(const ConnectionService&);
    public:
        ConnectionService();
        ~ConnectionService();

        bool    addConnection(std::size_t fdid);
        bool    addConnection(const Connection& );
        bool    removeConnection(std::size_t fdid);
        bool    hasConnection(std::size_t fdid) const;
        std::map<std::size_t, Socket *>::iterator findConnection(std::size_t fdid);
};


#endif // CONNECTIONSERVICE_HPP
