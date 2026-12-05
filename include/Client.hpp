#ifndef CLIENT_HPP
#define CLIENT_HPP


#include <string>
#include "ClientService.hpp"
#include "Config.hpp"
#include "Exception.hpp"
#include <cctype>

/**
 * @brief class represents a connected client
 * 
 * @details client has :
 * @param nickname : client unique Identifier with max of 9 characters .
 * @param username : client username .
 * @param hostname : client machine name .
 * @param hostuser : client host machine username . 
 *
 * @note nickname has to be unique . 
 *
 */

class Client
{
    private:
        std::string nickname;
        std::string username;
        std::string hostname;
        std::string hostuser;
        bool        registered;
        bool        signup;
        Client(const Client& copy);
        Client& operator=(const Client& other);
        void validateNickName(const std::string&)const;
    public:
        Client(const std::string& hostname);
        ~Client();
        const std::string&  getNickName(void) const;
        const std::string&  getUserName(void) const;
        const std::string&  getHostName(void) const;
        const std::string&  getHostUser(void) const;
        void                setNickName(const std::string& nickname);
        void                setUserName(const std::string& username);
        void                setHostUser(const std::string& hostuser);
        
        bool                isRegistered(void) const;
        bool                isSigned(void) const;
        void                doRegister(void);
        void                doSignup(void);

};

#endif // CLIENT_HPP

