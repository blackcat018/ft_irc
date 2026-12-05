#include <sys/socket.h>
#include <poll.h>
#include <cerrno>
#include <cstring>
#include "EventHandler.hpp"
#include "SignalHandler.hpp"
#include "Connection.hpp"
#include "Logger.hpp"
#include "Exception.hpp"
#include "Pollfd.hpp"
#include "Config.hpp"
#include "Messenger.hpp"

EventHandler::EventHandler(const std::string& pass):
serverPass(pass),
connectionController(connectionService, clientService, channelService, pollfdManager, bufferingService),
messagingService(clientService, channelService, pollfdManager, bufferingService),
chatController(clientService, channelService, messagingService, connectionController)
{}



EventHandler::~EventHandler()
{}




void EventHandler::eventListenerLoop(std::size_t sfd)
{
    pollfdManager.addToWatchList(sfd);
    while(!SignalHandler::isSignaled)
    {
        std::size_t size = pollfdManager.pollSize();
        struct pollfd * pollfds = pollfdManager.pollToWatch();

        if (poll(pollfds, size, -1) < 0)
        {
            if (errno == EINTR)
                continue;
            else
                throw Exception(std::string("poll: ") + strerror(errno));
        }
        for (size_t i = 0; i < size; i++)
        {
            Pollfd pfd((pollfds + i)->fd, (pollfds + i)->events, (pollfds + i)->revents);
            if (pfd.hasEvent() == false)
                continue;
            if ((std::size_t)pfd.getPollFD() == sfd)
            {
                if (pfd.events_triggered(POLLIN))
                {
                    Logger::getInstance().debug("{event} : new connection.");
                    connectHandler(sfd);
                }
                else
                    Logger::getInstance().warn("{event} : non valid event.");
                continue;
            }
            if (pfd.events_triggered(POLLERR | POLLNVAL))
            {
                Logger::getInstance().debug("{event} : very hard disconnection.");
                disconnectHandler(pfd.getPollFD());
                continue;
            }
            if (pfd.events_triggered(POLLHUP))
            {
                Logger::getInstance().debug("{event} : hard disconnection.");
                writeHandler(pfd.getPollFD());
                disconnectHandler(pfd.getPollFD());
                continue;
            }
            if (pfd.events_triggered(POLLIN))
            {
                Logger::getInstance().debug("{event} : stream has data to be processed.");
                readHandler(pfd.getPollFD());
            }
            if (pfd.events_triggered(POLLOUT))
            {
                Logger::getInstance().debug("{event} : stream has data to be sent.");
                writeHandler(pfd.getPollFD());
            }
        }
        pollfdManager.syncPoll();
    }
}


void EventHandler::connectHandler(std::size_t sfd)
{
    //NOTE : init all pending connections 
    connectionController.connect(sfd);
}


void EventHandler::disconnectHandler(std::size_t cfd)
{
    // TODO : notify all channels that client it leaving before remove client and connection .
    chatController.announceQuitting(cfd);
    connectionController.disconnect(cfd);
}



void EventHandler::readHandler(std::size_t cfd)
{
    char buffer[Config::BUFFER_DEFAULT_SIZE + 1];
    ssize_t bytes = recv(cfd, buffer, Config::BUFFER_DEFAULT_SIZE, 0);

    if (bytes == 0)
    {
        Logger::getInstance().debug("{event} : soft disconnection.");
        return disconnectHandler(cfd);
    }
    if (bytes < 0)
    {
        if (errno == EAGAIN || errno == EWOULDBLOCK)
            return;
        Logger::getInstance().warn("{event} : Failed to read data : " + std::string(strerror(errno)));
        return disconnectHandler(cfd);
    }
    buffer[bytes] = '\0';
    bufferingService.cachRecv(cfd, buffer);
    if (bufferingService.isBufferExhausted(cfd))
    {
        Logger::getInstance().debug("{buffer} : client tring to exhauste buffer.");
        try
        {Messenger::getInstance().sendMessage(cfd, Config::BUFFER_EXHAUSTED_MESSAGE);}
        catch (const Exception& e)
        {Logger::getInstance().warn(e.whats());}
        disconnectHandler(cfd);
        return;
    }
    if (bufferingService.hasFrame(cfd))
        Logger::getInstance().echo("WE HAVE FRAME NEED TO BE PARSED HERE !");
    // parse command and Produce output and set that pollfd has something to send .
    else
        Logger::getInstance().echo("WE HAVE DATA DOES NOT FORM A FRAME AND TO SMALL TO EXHAUSTED BUFFER !");
}


void EventHandler::writeHandler(std::size_t cfd)
{
    if (bufferingService.hasCachToSend(cfd) == true)
    {
        try
        {
            std::size_t sent = Messenger::getInstance().sendMessage(cfd, bufferingService.pullCach(cfd));
            bufferingService.syncSendOffset(cfd, sent);
            if (bufferingService.pullCach(cfd).empty())
                pollfdManager.removeEvent(cfd, POLLOUT);
        }
        catch(const Exception& e) {Logger::getInstance().warn(e.whats());}
    }
}
