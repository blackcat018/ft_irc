#ifndef CHATCONTROLLER_HPP
#define CHATCONTROLLER_HPP

#include <string>
#include <cstddef>
#include "ClientService.hpp"
#include "ChannelService.hpp"
#include "MessagingService.hpp"
#include "ConnectionController.hpp"


class ChatController
{
    private:
        ClientService&          clientService;
        ChannelService&         channelService;
        MessagingService&       messagingService;
        ConnectionController&   connectionController;

        ChatController(const ChatController&);
        ChatController& operator=(const ChatController&);
    
    public:
        ChatController(ClientService&, ChannelService&, MessagingService&, ConnectionController&);
        ~ChatController();
        void announceLeaving(std::size_t clientID, std::size_t channelID);
        void announceQuitting(std::size_t clientID);
        void announceJoining(std::size_t clientID, std::size_t channelID);
};


#endif // CHATCONTROLLER_HPP

