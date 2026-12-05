#include <algorithm>
#include "ConnectionService.hpp"
#include "Socket.hpp"

ConnectionService::ConnectionService()
{}

ConnectionService::~ConnectionService()
{
    std::map<std::size_t, Socket *>::iterator it;
    for (it = connections.begin(); it != connections.end(); it++)
        delete it->second;
    connections.clear();
}


bool    ConnectionService::addConnection(std::size_t fdid)
{
    connections[fdid] = new Socket(fdid);
    return hasConnection(fdid);
}


bool    ConnectionService::addConnection(const Connection& connection)
{
    return addConnection(connection.getCFD());
}


bool ConnectionService::hasConnection(std::size_t fdid) const
{
    return connections.find(fdid) != connections.end();
}


bool    ConnectionService::removeConnection(std::size_t fdid)
{
    std::map<std::size_t, Socket * >::iterator target = connections.find(fdid);
    if (target != connections.end())
    {
        delete target->second;
        connections.erase(target);
        return true;
    }
    return false;
}


std::map<std::size_t, Socket *>::iterator ConnectionService::findConnection(std::size_t fdid)
{
    return connections.find(fdid);
}


