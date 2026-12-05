
#include "Bot.hpp"
#include "Logger.hpp"
#include "MessagingService.hpp"
#include "Config.hpp"
#include "Exception.hpp"
#include "Messenger.hpp"

Bot::Bot(){}
Bot::~Bot(){}

Bot& Bot::getInstance(void)
{
    static Bot instance;
    return instance;
}



void Bot::welcome(std::size_t clientID)
{
    try
    {
        Messenger::getInstance().sendMessage(clientID, Config::BOT_NAME + " : " + Config::WELCOME_MESSAGE);
        Logger::getInstance().debug("{bot} : sent a welcome message");
    }
    catch(const Exception& e)
    {
        Logger::getInstance().warn("{bot} : could not send a welcome message : " + e.whats());
    }
}

void Bot::goodbye(std::size_t clientID)
{
    try
    {
        Messenger::getInstance().sendMessage(clientID, Config::BOT_NAME + " : " + Config::GOODBYE_MESSAGE);
        Logger::getInstance().debug("{bot} : has sent a goodbye message");
    }
    catch(const Exception& e)
    {
        Logger::getInstance().warn("{bot} : could not send a goodbye message : " + e.whats());
    }
}


