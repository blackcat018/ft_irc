#ifndef CLIENTSERVICE_HPP
#define CLIENTSERVICE_HPP


#include <map>
#include <string>
#include <cstddef>

class Client;

class ClientService
{
    private:
        std::map<std::size_t , Client * > clients;
        ClientService(const ClientService&);
        ClientService& operator=(const ClientService&);
    public:
        ClientService();
        ~ClientService();
        bool    addClient(std::size_t fdid, const std::string& addr);
        bool    removeClient(std::size_t fdid);
        bool    hasClient(std::size_t fdid) const;
        const Client& getClientByID(std::size_t fdid) const;
        Client& getClientByID(std::size_t fdid);
        bool isNickNameInUse(const std::string& nick, std::size_t excludeID) const;
        bool getClientIDByNick(const std::string& nick, std::size_t& outID) const;
};


#endif // CLIENTSERVICE_HPP

