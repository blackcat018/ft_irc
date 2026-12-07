#include "Channel.hpp"
#include "Exception.hpp"
#include "Validator.hpp"
#include "Config.hpp"


Channel::Channel(const std::string& name, const std::string& topic, const std::string& key, std::size_t limit, const std::string& modes):
name(name),
topic(topic),
key(key),
limit(limit),
modes(modes)
{
    Validator::validateChannelName(name);
    if (!topic.empty())
        Validator::validateChannelTopic(topic);
}

Channel::Channel(const std::string& name, const std::string& topic):
name(name),
topic(topic),
key(Config::CHANNEL_DEFAULT_KEY),
limit(Config::CHANNEL_DEFAULT_SUBSCRIBERS_LIMIT),
modes(Config::CHANNEL_DEFAULT_MODES)
{
    Validator::validateChannelName(name);
    if (!topic.empty())
        Validator::validateChannelTopic(topic);
}

Channel::~Channel(){}




const std::string& Channel::getChannelName(void) const {return this->name;}
const std::string& Channel::getChannelTopic(void) const {return this->topic;}
const std::string& Channel::getChannelKey(void) const {return this->key;}
std::size_t Channel::getChannelLimit(void) const {return this->limit;}
const std::string& Channel::getChannelModes(void) const {return this->modes;}

void Channel::setChannelName(const std::string& newname)
{
    Validator::validateChannelName(newname);
    this->name = newname;
}
void Channel::setChannelTopic(const std::string& newtopic)
{
    if (!newtopic.empty())
        Validator::validateChannelTopic(newtopic);
    this->topic = newtopic;
}
void Channel::setChannelKey(const std::string& newkey)
{
    this->key = newkey;
}
void Channel::setChannelLimit(std::size_t newlimit)
{
    this->limit = newlimit;
}
void Channel::setChannelModes(const std::string& newmodes)
{
    this->modes = newmodes;
}
