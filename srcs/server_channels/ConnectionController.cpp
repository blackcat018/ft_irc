#include <cerrno>
#include <cstring>
#include "ConnectionController.hpp"
#include "Connection.hpp"
#include "Logger.hpp"
#include "Bot.hpp"


ConnectionController::ConnectionController(ConnectionService& connectionService, ClientService& clientService, ChannelService& channelService, PollfdManager& pollfdManager, BufferingService& bufferingService):
connectionService(connectionService),
channelService(channelService),
clientService(clientService),
pollfdManager(pollfdManager),
bufferingService(bufferingService)
{}


ConnectionController::~ConnectionController(){}





void ConnectionController::connect(std::size_t sfd)
{
    while (true)
    {
        Connection connection(sfd);

        if(connection.acceptConnection() == false)
        {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                Logger::getInstance().debug("{connection} : all clients connections established .");
            else
                Logger::getInstance().warn("{connection} : Failed to establish new connection :" + std::string(strerror(errno)));
            break;
        }
        if (connectionService.addConnection(connection.getCFD()) == false)
        {
            Logger::getInstance().warn("{connection} : Failed to add new connection.");
            connection.destroyConnection();
            return;
    
        }
        if (clientService.addClient(connection.getCFD(), connection.getClientHostName()) == false)
        {
            Logger::getInstance().warn("{connection} : Failed to add new client.");
            connectionService.removeConnection(connection.getCFD());
            return;
        }
        pollfdManager.addToWaitingList(connection.getCFD());
        Logger::getInstance().info("{connection} : New connection has been established.");
        Bot::getInstance().welcome(connection.getCFD());
    }
}



void ConnectionController::disconnect(std::size_t cfd)
{
    if (channelService.unSubscribeAll(cfd))
    {
        Logger::getInstance().debug("{disconnection} : client unsubscribed all channels.");
        if (clientService.removeClient(cfd))
        {
            Logger::getInstance().debug("{disconnection} : client has been removed.");
            if (connectionService.removeConnection(cfd))
            {
                Logger::getInstance().debug("{disconnection} : connection has been closed.");
                if (bufferingService.destroyBuffering(cfd))
                {        
                    Logger::getInstance().debug("{disconnection} : buffer memory has been destroyed.");        
                    if (pollfdManager.ignore(cfd))
                        Logger::getInstance().info("{disconnection} : connection has been closed.");
                }else
                    Logger::getInstance().warn("{disconnection} : Faild to remove buffer.");
            }else
                Logger::getInstance().warn("{disconnection} : Faild to remove connection.");
        }
        else
            Logger::getInstance().warn("{disconnection} : Faild to remove client.");
    }
}
