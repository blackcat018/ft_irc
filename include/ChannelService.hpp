#ifndef CHANNELSERVICE_HPP
#define CHANNELSERVICE_HPP

#include <map>
#include <vector>
#include <cstddef>
#include <string>


class Channel;

class ChannelService
{
    private:
        std::size_t nextID;
        std::map<std::size_t, Channel * > channels;
        std::map<std::size_t, std::vector<std::size_t> > subscribers;
        std::map<std::size_t, std::vector<std::size_t> > moderators;
        std::map<std::size_t, std::vector<std::size_t> > invitee;
        ChannelService(const ChannelService&);
        ChannelService& operator=(const ChannelService&);
    public:
        ChannelService();
        ~ChannelService();


        void addChannel(const std::string& name, const std::string& topic, std::size_t ownerId);
        bool removeChannel(std::size_t channelID);
        std::size_t getChannelID(const std::string&) const;
        bool hasChannel(const std::string& name) const;
        bool hasChannel(std::size_t id) const;
        const Channel& getChannelByID(std::size_t id) const;
        Channel& getChannelByID(std::size_t id);

        bool subscribe(std::size_t channelID, std::size_t clientID);
        bool unSubscribe(std::size_t channelID, std::size_t clientID);
        bool unSubscribeAll(std::size_t clientID);
        bool isSubscribed(std::size_t channelID, std::size_t clientID)const ;
        bool hasSubscribers(std::size_t channelID) const;


        bool addModerator(std::size_t channelID, std::size_t clientID);
        bool removeModerator(std::size_t channelID, std::size_t clientID);
        bool isModerator(std::size_t channelID, std::size_t clientID) const;
        bool hasModerator(std::size_t channelID)const;

        bool invite(std::size_t channelID, std::size_t clientID);
        bool unInvite(std::size_t channelID, std::size_t clientID);
        bool isInvited(std::size_t channelID, std::size_t clientID) const;
        const std::map<std::size_t, Channel *>& getAllChannels(void) const;
        const std::vector<std::size_t>& getAllSubscribers(std::size_t channelID) const;
};


#endif // CHANNELSERVICE_HPP



