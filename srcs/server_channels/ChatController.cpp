#include "ChatController.hpp"



ChatController::ChatController(ClientService& cls, ChannelService& chs, MessagingService& mgs, ConnectionController& cos):
clientService(cls),
channelService(chs),
messagingService(mgs),
connectionController(cos)
{}

ChatController::~ChatController(){}



void ChatController::announceLeaving(std::size_t id, std::size_t channelID)
{
    (void)id;
    (void)channelID;
    //TODO : check if registered and if signed up . 

}

void ChatController::announceJoining(std::size_t id, std::size_t channelID)
{
    (void)id;
    (void)channelID;
    //TODO : check if registered and if signed up .

}


void ChatController:: announceQuitting(std::size_t id)
{
    //TODO : check if registered and if signed up .
    messagingService.broadcastQuitting(id);
}

