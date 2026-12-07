#include "Client.hpp"


Client::Client(const std::string& hostname):
nickname(""),
username(""),
hostname(hostname),
hostuser(""),
registered(false),
signup(false)
{}

Client::~Client()
{
}

const std::string&  Client::getNickName(void) const {return this->nickname;}
const std::string&  Client::getUserName(void) const {return this->username;}
const std::string&  Client::getHostName(void) const {return this->hostname;}
const std::string&  Client::getHostUser(void) const {return this->hostuser;}

void Client::setNickName(const std::string& nickname)
{
    validateNickName(nickname);
    this->nickname = nickname;
}
void Client::setUserName(const std::string& username){this->username = username;}
void Client::setHostUser(const std::string& hostuser){this->hostuser = hostuser;}

void                Client::doRegister(void) {this->registered = true;}
void                Client::doSignup(void) {this->signup = true;}
bool                Client::isRegistered(void) const {return this->registered;}
bool                Client::isSigned(void) const {return this->signup;}


static bool isSpecialChar(char c)
{
    return (c == '\\' || c == '[' || c == ']'
            || c == '`' || c == '_' || c == '^'
            || c == '{' || c == '|' || c == '}');
}

void Client::validateNickName(const std::string& nick) const
{
    if (nick.empty() || nick.length() > Config::USER_NICKNAME_LIMIT)
        throw Exception("Nickname is too long!");
    if (!std::isalpha(static_cast<unsigned char>(nick[0])) && !isSpecialChar(nick[0]))
        throw Exception("Erroneous nickname");
    for (size_t i = 1; i < nick.length(); i++)
    {
        if (!std::isalnum(static_cast<unsigned char>(nick[i]))
            && !isSpecialChar(nick[i]) && nick[i] != '-')
            throw Exception("Erroneous nickname");
    }
}
