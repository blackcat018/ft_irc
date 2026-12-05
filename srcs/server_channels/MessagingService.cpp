#include "MessagingService.hpp"
#include "Channel.hpp"
#include "Client.hpp"
#include "Logger.hpp"
#include <map>
#include <vector>

MessagingService::MessagingService(ClientService& clientService, ChannelService& channelService, PollfdManager& pollfdManager, BufferingService& bufferingService):
clientService(clientService),
channelService(channelService),
pollfdManager(pollfdManager),
bufferingService(bufferingService)
{}




MessagingService::~MessagingService(){}


bool MessagingService::notify(std::size_t senderID, std::size_t receiverID, const std::string& message)
{
    if (clientService.hasClient(senderID) == true)
    {
        if (clientService.hasClient(receiverID))
        {
            bufferingService.cachSend(receiverID, message);
            pollfdManager.addEvent(receiverID, POLLOUT);
            return true;
        }
        else
            Logger::getInstance().warn("{notify} : you try to notify non existing client");
    }
    else
        Logger::getInstance().warn("{notify} : you try to notify with non existing client");
    return false;
}


void MessagingService::broadcastJoining(std::size_t clientID, std::size_t channelID)
{
    if (clientService.hasClient(clientID) == true)
    {
        if (channelService.hasChannel(channelID))
        {
            const Client& client = clientService.getClientByID(clientID);
            const Channel& channel = channelService.getChannelByID(channelID);
            if (client.isRegistered())
            {
                const std::string quitMsg = ":" + client.getNickName() + "!" + client.getUserName() + "@" + client.getHostName() + " Join " + channel.getChannelName() + "\r\n";
                broadcast(clientID, channelID, quitMsg);
            }
        }
    }
}


void MessagingService::broadcastLeaving(std::size_t clientID, std::size_t channelID)
{
    if (clientService.hasClient(clientID) == true)
    {
        if (channelService.hasChannel(channelID))
        {
            const Client& client = clientService.getClientByID(clientID);
            const Channel& channel = channelService.getChannelByID(channelID);
            if (client.isRegistered())
            {
                const std::string quitMsg = ":" + client.getNickName() + "!" + client.getUserName() + "@" + client.getHostName() + " Leaving " + channel.getChannelName() + "\r\n";
                broadcast(clientID, channelID, quitMsg);
            }
        }
    }
}

void MessagingService::broadcastQuitting(std::size_t clientID)
{
    if (clientService.hasClient(clientID) == true)
    {
        const Client& client = clientService.getClientByID(clientID);
        if (client.isRegistered())
        {
            const std::string quitMsg = ":" + client.getNickName() + "!" + client.getUserName() + "@" + client.getHostName() + " QUIT :Client Quit\r\n";
            broadcast(clientID, quitMsg);
        }
    }
}


void MessagingService::broadcast(std::size_t clientID, std::size_t channelID, const std::string& message)
{
    if (clientService.hasClient(clientID) == true)
    {
        if (channelService.hasChannel(channelID) == true)
        {
            std::vector<std::size_t> subscribers = channelService.getAllSubscribers(channelID);
            for (std::vector<std::size_t>::iterator it = subscribers.begin(); it != subscribers.end(); it++)
                if (*it != clientID)
                    if (notify(clientID, *it, message))
                        Logger::getInstance().debug("{broadcast} : subscriber notified successfuly");
        }
        else
            Logger::getInstance().warn("{broadcast} : you try to broadcast to non existing channel");
    }
    else
        Logger::getInstance().warn("{broadcast} : you try to broadcast with non existing client");
}


void MessagingService::broadcast(std::size_t clientID, const std::string& message)
{
    const std::map<std::size_t, Channel *>& channels = channelService.getAllChannels();
    std::map<std::size_t, Channel *>::const_iterator it;
    for (it = channels.begin(); it != channels.end(); it++)
    {
        if (channelService.isSubscribed(it->first, clientID))
                broadcast(clientID, it->first, message);
    }
}

