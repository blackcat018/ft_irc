#include <sys/socket.h>
#include <cerrno>
#include <cstring>
#include "Messenger.hpp"
#include "Exception.hpp"
#include "Logger.hpp"


Messenger::Messenger(){}
Messenger::~Messenger(){}



Messenger& Messenger::getInstance(void)
{
    static Messenger instance;
    return instance;
}


std::size_t Messenger::sendMessage(std::size_t fd, const std::string& message) const
{
    int result = send(fd, message.c_str(), message.length(), 0);
    if (result < 0)
        throw Exception("{message} : Faild to send message : " + std::string(strerror(errno)));
    return (std::size_t)result;
}

