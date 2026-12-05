#ifndef MESSAGINGSERVICE_HPP
#define MESSAGINGSERVICE_HPP

#include <cstddef>
#include <string>
#include "ChannelService.hpp"
#include "ClientService.hpp"
#include "PollfdManager.hpp"
#include "BufferingService.hpp"


class MessagingService
{
    private:
        ClientService&      clientService;
        ChannelService&     channelService;
        PollfdManager&      pollfdManager;
        BufferingService&   bufferingService;
        MessagingService(const MessagingService&);
        MessagingService& operator=(const MessagingService&);

    public:
        MessagingService(ClientService&, ChannelService&, PollfdManager&, BufferingService&);
        ~MessagingService();
        bool notify(std::size_t senderID, std::size_t receiverID, const std::string& message);
        void broadcastJoining(std::size_t clientID, std::size_t channelID);
        void broadcastLeaving(std::size_t clientID, std::size_t channelID);
        void broadcastQuitting(std::size_t clientID);
        void broadcast(std::size_t senderID, const std::string& message);
        void broadcast(std::size_t senderID, std::size_t channelID, const std::string& message);
};

#endif // MESSAGINGSERVICE_HPP
