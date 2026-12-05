#include <algorithm>
#include "Validator.hpp"
#include "Utils.hpp"
#include "Exception.hpp"
#include "Config.hpp"

void Validator::validatePassword(const std::string& password)
{
    if (password.empty())
        throw Exception("argument: Invalid empty password.");  
}



int  Validator::validatePort(const std::string& port)
{
    if (port.empty())
        throw Exception("argument: Invalid empty port.");
    if (Utils::isAllWhitespace(port))
        throw Exception("argument: Invalid port.");
    if (!Utils::isAllDigits(port))
        throw Exception("argument: Invalid port.");
    return validatePort(Utils::atoi(port));
}


int Validator::validatePort(int port)
{
    if (port < 0 || (std::size_t)port > Config::MAX_PORT_RANGE)
        throw Exception("argument: Invalid port.");
    return port;
}



void Validator::validateChannelName(const std::string& name)
{
    if (name.empty() || Utils::isAllWhitespace(name))
        throw Exception("Empty channel name");
    if (name.size() > Config::CHANNEL_NAME_LIMIT)
        throw Exception("Too Long channel name : " + name);
    if (name.at(0) != '#' && name.at(0) != '&')
        throw Exception("Channel name `" + name + "` should start with # or &");
    if (name.find('\a') != std::string::npos)
        throw Exception("Channel name `" + name + "` should not contain Ctr+G (ascii 7)");
    if (name.find(',') != std::string::npos)
        throw Exception("Channel name `" + name + "` should not contain comma (,)");
    if (Utils::hasWhiteSpace(name))
        throw Exception("Channel name `" + name + "` should not contain space (' ')");
}

void Validator::validateChannelTopic(const std::string& topic)
{
    if (topic.empty() || Utils::isAllWhitespace(topic))
        throw Exception("Empty channel topic");
    if (topic.size() > Config::CHANNEL_TOPIC_LIMIT)
        throw Exception("Too Long channel topic : " + topic);
}

