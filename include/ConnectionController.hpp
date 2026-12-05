#ifndef CONNECTIONCONTROLLER_HPP
#define CONNECTIONCONTROLLER_HPP

#include <cstddef>
#include "ConnectionService.hpp"
#include "ChannelService.hpp"
#include "ClientService.hpp"
#include "PollfdManager.hpp"
#include "BufferingService.hpp"


class ConnectionController
{
    private:
        ConnectionService&  connectionService;
        ChannelService&     channelService;
        ClientService&      clientService;
        PollfdManager&      pollfdManager;
        BufferingService&   bufferingService;
        ConnectionController(const ConnectionController&);
        ConnectionController& operator=(const ConnectionController&);
    
    public:
        ConnectionController(ConnectionService&, ClientService&, ChannelService&, PollfdManager&, BufferingService&);
        ~ConnectionController();
        void disconnect(std::size_t cfd);
        void connect(std::size_t sfd);
};


#endif // CONNECTIONCONTROLLER_HPP
