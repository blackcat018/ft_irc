#ifndef DISPATCH_HPP
#define DISPATCH_HPP

#include <iostream>
#include "ChannelService.hpp"
#include "MessagingService.hpp"
#include "parser.hpp"
#include "Client.hpp"
#include "ClientService.hpp"
#include "Utils.hpp"
#include "Channel.hpp"
#include "ChannelService.hpp"
#include <string>
#include <map>
#include <vector>
#include <sstream>
#include <cstdlib>

struct t_modeCtx
{
    std::size_t         clientID;
    std::size_t         chanID;
    std::string         nick;
    const t_message     &msg;
    Channel             &chan;
    ChannelService      &channels;
    ClientService       &clients;
    MessagingService    &messaging;
    bool                adding;
    std::size_t         argIdx;
    std::string         appliedModes;
    std::string         appliedArgs;

    t_modeCtx(std::size_t cid, std::size_t chid, const std::string &n,
              const t_message &m, Channel &ch, ChannelService &chs,
              ClientService &cls, MessagingService &ms)
        : clientID(cid), chanID(chid), nick(n), msg(m), chan(ch),
          channels(chs), clients(cls), messaging(ms), adding(true), argIdx(2) {}
};

class Dispatch
{
    private:
        Dispatch();
        Dispatch(const Dispatch&cpy);
        Dispatch& operator=(const Dispatch&op);

        typedef void (Dispatch::*CommandHandler)(std::size_t clientID, const t_message &msg);

        const std::string &serverPass;
        ClientService &clientService;
        ChannelService &channelService;
        MessagingService &messagingService;
        std::map<std::string, CommandHandler> _handlers;
        bool _disconnectClient;

        //authConnectio
        void HandleCap(std::size_t clientID, const t_message &msg);
        void HandlePass(std::size_t clientID, const t_message &msg);
        void HandleNick(std::size_t clientID, const t_message &msg);
        void HandleUser(std::size_t clientID, const t_message &msg);
        void HandleQuit(std::size_t clientID, const t_message &msg);
        //keep alive
        void HandleHelp(std::size_t clientID, const t_message & msg);
        void HandlePing(std::size_t clientID, const t_message &msg);
        //messaging
        void HandlePrivmsg(std::size_t clientID, const t_message &msg);
        void HandleNotice(std::size_t clientID, const t_message &msg);
        //channels
        void HandleJoin(std::size_t clientID, const t_message &msg);
        void HandlePart(std::size_t clientID, const t_message &msg);
        // //Control
        void HandleKick(std::size_t clientID, const t_message &msg);
        void HandleTopic(std::size_t clientID, const t_message &msg);
        void HandleInvite(std::size_t clientID, const t_message &msg);
        void HandleMode(std::size_t clientID, const t_message &msg);
        //helper funcs
        void tryFinishRegistration(std::size_t clientID);
        void sendToTarget(std::size_t clientID, const t_message &msg, bool isNotice);
    public: 
        Dispatch(const std::string &pass, ClientService &clients, ChannelService &channels, MessagingService &messaging);
        ~Dispatch();
        bool execute(std::size_t clientID, const t_message &msg);
        std::string getTarget(const Client &client) const;
};

#endif
