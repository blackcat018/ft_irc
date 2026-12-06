
#include <algorithm>
#include "ChannelService.hpp"
#include "Channel.hpp"
#include "Logger.hpp"
#include "Exception.hpp"

// Constructor
ChannelService::ChannelService() : nextID(1)
{
}

// Destructor
ChannelService::~ChannelService()
{
    std::map<std::size_t, Channel *>::iterator it;
    for (it = channels.begin(); it != channels.end(); ++it)
        delete it->second;
    channels.clear();
    subscribers.clear();
    moderators.clear();
    invitee.clear();
}

// Add a new channel
void ChannelService::addChannel(const std::string& name, const std::string& topic, std::size_t ownerId)
{
    if (hasChannel(name))
        throw Exception(name + ": already in use try an other channel name.");
    channels[nextID] = new Channel(name, topic);
    subscribers[nextID] = std::vector<std::size_t>(1, ownerId);
    moderators[nextID] = std::vector<std::size_t>(1, ownerId);
    Logger::getInstance().debug("{channel} : created successfuly");
    ++nextID;
}

// Remove a channel
bool ChannelService::removeChannel(std::size_t cid)
{
    std::map<std::size_t, Channel *>::iterator cha = channels.find(cid);
    if (cha == channels.end())
        return false;
    Logger::getInstance().debug("{channel} : removed successfuly");
    delete cha->second;
    channels.erase(cha);
    subscribers.erase(cid);
    moderators.erase(cid);
    invitee.erase(cid);
    return true;
}

// Get channel ID by name
std::size_t ChannelService::getChannelID(const std::string& name) const
{
    std::map<std::size_t, Channel *>::const_iterator it;

    for (it = channels.begin(); it != channels.end(); ++it)
    {
        if (name == it->second->getChannelName())
            return it->first;
    }
    return 0; // since channelId start from 1,  0 means channel not found .
}

// Check if channel exists by name
bool ChannelService::hasChannel(const std::string& name) const
{
    std::map<std::size_t, Channel *>::const_iterator it;
    for (it = channels.begin(); it != channels.end(); ++it)
    {
        if (name == it->second->getChannelName())
            return true;
    }
    return false;
}

// Check if channel exists by id
bool ChannelService::hasChannel(std::size_t id) const
{
    return channels.find(id) != channels.end();
}


const Channel& ChannelService::getChannelByID(std::size_t id) const
{
    std::map<std::size_t, Channel *>::const_iterator chid = channels.find(id);
    if (chid == channels.end())
        throw Exception("{channelservice} : tring to get channel by id which is not exist: (Hint) : use hasChannel first");
    Channel * channel = chid->second;
    if (channel == NULL)
        throw Exception("{channelservice} : dangling channel ID");
    return *channel;
}


Channel& ChannelService::getChannelByID(std::size_t id)
{
    std::map<std::size_t, Channel *>::iterator chid = channels.find(id);
    if (chid == channels.end())
        throw Exception("{channelservice} : tring to get channel by id which is not exist: (Hint) : use hasChannel first");
    Channel * channel = chid->second;
    if (channel == NULL)
        throw Exception("{channelservice} : dangling channel ID");
    return *channel;
}

// Subscribe a client
bool ChannelService::subscribe(std::size_t channelID, std::size_t clientID)
{
    if (channels.find(channelID) == channels.end())
        return false;
    std::vector<std::size_t>& subs = subscribers[channelID];
    if (std::find(subs.begin(), subs.end(), clientID) != subs.end())
        return false;
    Logger::getInstance().debug("{channel} : subscribed successfuly");
    subs.push_back(clientID);
    return true;
}

// Unsubscribe all channels
bool ChannelService::unSubscribeAll(std::size_t clientID)
{
    std::vector<std::size_t> channelIDs;

    for (std::map<std::size_t, Channel *>::const_iterator it = channels.begin();
         it != channels.end(); ++it)
    {
        if (isSubscribed(it->first, clientID))
            channelIDs.push_back(it->first);
    }

    for (std::size_t i = 0; i < channelIDs.size(); ++i)
        unSubscribe(channelIDs[i], clientID);

    return true;
}

// Unsubscribe a client
bool ChannelService::unSubscribe(std::size_t channelID, std::size_t clientID)
{
    std::map<std::size_t, std::vector<std::size_t> >::iterator it = subscribers.find(channelID);
    if (it == subscribers.end())
        return false;
    std::vector<std::size_t>& subs = it->second;
    std::vector<std::size_t>::iterator target = std::find(subs.begin(), subs.end(), clientID);
    if (target == subs.end())
        return false;
    Logger::getInstance().debug("{channel} : unsubscribed successfuly");
    subs.erase(target);
    if (subs.empty())
        removeChannel(channelID);
    return true;
}

// Check if a client is subscribed
bool ChannelService::isSubscribed(std::size_t channelID, std::size_t clientID) const
{
    std::map<std::size_t, std::vector<std::size_t> >::const_iterator it = subscribers.find(channelID);
    if (it == subscribers.end())
        return false;
    const std::vector<std::size_t>& subs = it->second;
    return std::find(subs.begin(), subs.end(), clientID) != subs.end();
}

// Add a moderator
bool ChannelService::addModerator(std::size_t channelID, std::size_t clientID)
{
    if (!hasChannel(channelID) || !isSubscribed(channelID, clientID))
        return false;
    std::vector<std::size_t>& mods = moderators[channelID];
    if (std::find(mods.begin(), mods.end(), clientID) != mods.end())
        return false;

    mods.push_back(clientID);
    Logger::getInstance().debug("{channel} : moderator added successfully");
    return true;
}

// Remove a moderator
bool ChannelService::removeModerator(std::size_t channelID, std::size_t clientID)
{
    std::map<std::size_t, std::vector<std::size_t> >::iterator it = moderators.find(channelID);
    if (it == moderators.end())
        return false;
    std::vector<std::size_t>& mods = it->second;
    std::vector<std::size_t>::iterator target =
        std::find(mods.begin(), mods.end(), clientID);
    if (target == mods.end())
        return false;
    Logger::getInstance().debug("{channel} : dismoderate successfuly");
    mods.erase(target);
    return true;
}

// Invite a client
bool ChannelService::invite(std::size_t channelID, std::size_t clientID)
{
    if (channels.find(channelID) == channels.end())
        return false;
    std::vector<std::size_t>& invites = invitee[channelID];
    if (std::find(invites.begin(), invites.end(), clientID) != invites.end())
        return false;
    Logger::getInstance().debug("{channel} : invite successfuly");
    invites.push_back(clientID);
    return true;
}

// Remove an invitation
bool ChannelService::unInvite(std::size_t channelID, std::size_t clientID)
{
    std::map<std::size_t, std::vector<std::size_t> >::iterator it = invitee.find(channelID);
    if (it == invitee.end())
        return false;
    std::vector<std::size_t>& invites = it->second;
    std::vector<std::size_t>::iterator target =
        std::find(invites.begin(), invites.end(), clientID);
    if (target == invites.end())
        return false;
    Logger::getInstance().debug("{channel} : unInvite successfuly");
    invites.erase(target);
    return true;
}

// Check if a client is invited
bool ChannelService::isInvited(std::size_t channelID, std::size_t clientID) const
{
    std::map<std::size_t, std::vector<std::size_t> >::const_iterator it = invitee.find(channelID);
    if (it == invitee.end())
        return false;
    const std::vector<std::size_t>& invites = it->second;
    return std::find(invites.begin(), invites.end(), clientID) != invites.end();
}


// get all channels
const std::map<std::size_t, Channel *>& ChannelService::getAllChannels(void) const
{
    return channels;
}

const std::vector<std::size_t>& ChannelService::getAllSubscribers(std::size_t channelID) const
{
    std::map<std::size_t, std::vector<std::size_t> >::const_iterator subs = subscribers.find(channelID);
    if (subs == subscribers.end())
        throw Exception("{channelservice} : channel subscribers not found");
    return subs->second;
}


bool ChannelService::hasSubscribers(std::size_t channelID) const
{
    std::map<std::size_t, std::vector<std::size_t> >::const_iterator it =
        subscribers.find(channelID);

    if (it == subscribers.end())
        return false;

    return !it->second.empty();
}


bool ChannelService::isModerator(std::size_t channelID, std::size_t clientID) const
{
    std::map<std::size_t, std::vector<std::size_t> >::const_iterator it =
        moderators.find(channelID);

    if (it == moderators.end())
        return false;

    const std::vector<std::size_t>& mods = it->second;

    return std::find(mods.begin(), mods.end(), clientID) != mods.end();
}

bool ChannelService::hasModerator(std::size_t channelID) const
{
    std::map<std::size_t, std::vector<std::size_t> >::const_iterator it =
        moderators.find(channelID);

    if (it == moderators.end())
        return false;

    return !it->second.empty();
}

