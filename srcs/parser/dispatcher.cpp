#include "Dispatch.hpp"

Dispatch::Dispatch(const std::string &pass, ClientService &clients, ChannelService &channels, MessagingService &messaging) : serverPass(pass), clientService(clients), channelService(channels), messagingService(messaging)
{
    _disconnectClient = false;
    _handlers["CAP"] = &Dispatch::HandleCap;
    _handlers["PASS"] = &Dispatch::HandlePass;
    _handlers["NICK"] = &Dispatch::HandleNick;
    _handlers["USER"] = &Dispatch::HandleUser;
    _handlers["QUIT"] = &Dispatch::HandleQuit;
    _handlers["PING"] = &Dispatch::HandlePing;
    _handlers["PRIVMSG"] = &Dispatch::HandlePrivmsg;
    _handlers["NOTICE"] = &Dispatch::HandleNotice;
    _handlers["JOIN"] = &Dispatch::HandleJoin;
    _handlers["PART"] = &Dispatch::HandlePart;
    _handlers["KICK"] = &Dispatch::HandleKick;
    _handlers["TOPIC"] = &Dispatch::HandleTopic;
    _handlers["INVITE"] = &Dispatch::HandleInvite;
    _handlers["MODE"] = &Dispatch::HandleMode;
    _handlers["HELP"] = &Dispatch::HandleHelp;
}

Dispatch::~Dispatch(){}

//Handshake

std::string Dispatch::getTarget(const Client& client) const
{
    std::string target;
    if (client.getNickName().empty())
        target = "*";
    else
        target = client.getNickName();
    return target;
}

void Dispatch::HandleHelp(std::size_t clientID, const t_message &msg)
{
    (void)msg;
    std::string nick = clientService.getClientByID(clientID).getNickName();
    if (nick.empty())
        nick = "*";
    messagingService.notify(clientID, clientID, ":ircserv NOTICE " + nick
        + " :Available commands: PASS NICK USER PING PONG QUIT JOIN PART TOPIC INVITE KICK MODE PRIVMSG NOTICE HELP\r\n");
}

void Dispatch::HandleCap(std::size_t clientID, const t_message &msg)
{
    if(msg.param.empty())
        return;
    if(msg.param[0] == "LS")
    {
        Client &client = clientService.getClientByID(clientID);
        std::string target = getTarget(client);
        messagingService.notify(clientID,clientID,":ircserv CAP " + target + " LS :\r\n");
    }
}

void Dispatch::HandlePass(std::size_t clientID, const t_message &msg)
{
    Client &client = clientService.getClientByID(clientID);
    std::string target = getTarget(client);
    if(client.isRegistered() || client.isSigned()){
        messagingService.notify(clientID,clientID,":ircserv 462 " + target + " :You may not reregister\r\n");
        return;
    }
    if(msg.param.empty() || msg.param[0].empty())
    {
        messagingService.notify(clientID,clientID,":ircserv 461 " + target + " PASS :Not enough parameters\r\n");
        return;
    }
    if(msg.param[0] != serverPass)
    {
        messagingService.notify(clientID,clientID,":ircserv 464 " + target + " :Password incorrect\r\n");
        return;
    }
    client.doSignup();
}

void Dispatch::tryFinishRegistration(std::size_t clientID)
{
    Client &client = clientService.getClientByID(clientID);
    // std::string target = getTarget(client);
    if(client.isSigned() && !client.isRegistered() && !client.getNickName().empty() && !client.getUserName().empty())
    {
        client.doRegister();
        messagingService.notify(clientID,clientID,":ircserv 001 " + client.getNickName() + " :" + Config::WELCOME_MESSAGE);
        messagingService.notify(clientID, clientID, ":ircserv 002 " + client.getNickName() + " :Your host is ircserv, running version 1.0\r\n");
        messagingService.notify(clientID, clientID, ":ircserv 003 " + client.getNickName() + " :This server was created today\r\n");
        messagingService.notify(clientID, clientID, ":ircserv 004 " + client.getNickName() + " ircserv 1.0 o itkol\r\n");;
    }
}

void Dispatch::HandleNick(std::size_t clientID, const t_message &msg)
{
    Client &client = clientService.getClientByID(clientID);
    std::string target = getTarget(client);
    if(!client.isSigned())
    {
        messagingService.notify(clientID,clientID,":ircserv 451 * :You have not registered\r\n");
        return;
    }
    if(msg.param.empty() || msg.param[0].empty())
    {
        messagingService.notify(clientID,clientID,":ircserv 431 " + target + " :No nickname given\r\n");
        return;
    }
    if(clientService.isNickNameInUse(msg.param[0], clientID))
    {
        messagingService.notify(clientID,clientID,":ircserv 433 " + target + " " + msg.param[0] + " :Nickname is already in use\r\n");
        return;
    }
    std::string oldNick = client.getNickName();
    try
    {
        client.setNickName(msg.param[0]);
    }
    catch(...)
    {
        messagingService.notify(clientID,clientID,":ircserv 432 " + target + " " + msg.param[0] + " :Erroneous nickname\r\n");
        return;
    }
    if(client.isRegistered())
    {
        messagingService.notify(clientID,clientID,":" + oldNick + "!" + client.getUserName() + "@" + client.getHostName() + " NICK :" + msg.param[0] + "\r\n");
        messagingService.broadcast(clientID,":" + oldNick + "!" + client.getUserName() + "@" + client.getHostName() + " NICK :" + msg.param[0] + "\r\n");
    }
    tryFinishRegistration(clientID);
}

void Dispatch::HandleUser(std::size_t clientID, const t_message &msg)
{
    Client &client = clientService.getClientByID(clientID);
    std::string target = getTarget(client);
    // if (client.isRegistered())
    // {
    //     messagingService.notify(clientID, clientID, ":ircserv 462 " + client.getNickName() + " :You may not reregister\r\n");
    //     return;
    // }
    if (client.isRegistered() || !client.getUserName().empty())
    {
        std::string target = client.getNickName().empty() ? "*" : client.getNickName();
        messagingService.notify(clientID, clientID, ":ircserv 462 " + target + " :You may not reregister\r\n");
        return;
    }
    if(!client.isSigned())
    {
        messagingService.notify(clientID,clientID,":ircserv 451 * :You have not registered\r\n");
        return;
    }
    if (client.isRegistered())
    {
        messagingService.notify(clientID, clientID, ":ircserv 462 " + client.getNickName() + " :You may not reregister\r\n");
        return;
    }
    if(!((msg.param.size() >= 3 && !msg.trail.empty()) || msg.param.size() >= 4))
    {
        messagingService.notify(clientID,clientID,":ircserv 461 " + target + " USER :Not enough parameters\r\n");
        return;
    }
    client.setUserName(msg.param[0]);
    if(!msg.trail.empty())
        client.setHostUser(msg.trail);
    else
        client.setHostUser(msg.param[3]);
    tryFinishRegistration(clientID);
}

void Dispatch::HandlePing(std::size_t clientID, const t_message &msg)
{
    Client &client = clientService.getClientByID(clientID);
    std::string target = getTarget(client);
    if((msg.param.empty() || msg.param[0].empty()) && msg.trail.empty())
    {
        messagingService.notify(clientID,clientID,":ircserv PONG ircserv\r\n");
        return;
    }
    std::string token;
    if(!msg.trail.empty())
        token = msg.trail;
    else
        token = msg.param[0];
    messagingService.notify(clientID,clientID,":ircserv PONG ircserv :" + token + "\r\n");
}

void Dispatch::HandleQuit(std::size_t clientID, const t_message &msg)
{
    Client &client = clientService.getClientByID(clientID);
    std::string reason;
    if(!msg.trail.empty())
        reason = msg.trail;
    else if(!msg.param.empty())
        reason = msg.param[0];
    else
        reason = Config::GOODBYE_MESSAGE;
    if(client.isRegistered())
        messagingService.broadcast(clientID,":" + client.getNickName() + "!" + client.getUserName() + "@" + client.getHostName() + " QUIT :" + reason + "\r\n");
    messagingService.notify(clientID,clientID,"ERROR :Closing Link: " + client.getHostName() + " (" + reason + ")\r\n");
    _disconnectClient = true;
}

void Dispatch::sendToTarget(std::size_t clientID, const t_message &msg, bool isNotice)
{
    Client &sender = clientService.getClientByID(clientID);
    std::string senderNick = sender.getNickName();

    if (msg.param.empty() || msg.param[0].empty())
    {
        if (!isNotice)
            messagingService.notify(clientID, clientID, ":ircserv 411 " + senderNick + " :No recipient given (" + msg.command + ")\r\n");
        return;
    }
    std::string text;
    if (!msg.trail.empty())
        text = msg.trail;
    else if (msg.param.size() > 1)
        text = msg.param[1];
    if (text.empty())
    {
        if (!isNotice)
            messagingService.notify(clientID, clientID, ":ircserv 412 " + senderNick + " :No text to send\r\n");
        return;
    }
    std::string cmd;
    if (isNotice)
        cmd = "NOTICE";
    else
        cmd = "PRIVMSG";
    std::string target = msg.param[0];
    std::string payload = ":" + senderNick + "!" + sender.getUserName() + "@" + sender.getHostName() + " " + cmd + " " + target + " :" + text + "\r\n";
    if (target[0] == '#' || target[0] == '&')
    {
        std::size_t chanID = channelService.getChannelID(target);
        if (chanID == 0)
        {
            if (!isNotice)
                messagingService.notify(clientID, clientID, ":ircserv 403 " + senderNick + " " + target + " :No such channel\r\n");
            return;
        }
        if (!channelService.isSubscribed(chanID, clientID))
        {
            if (!isNotice)
                messagingService.notify(clientID, clientID, ":ircserv 404 " + senderNick + " " + target + " :Cannot send to channel\r\n");
            return;
        }
        messagingService.broadcast(clientID, chanID, payload);
    }
    else
    {
        std::size_t targetID = 0;
        if (!clientService.getClientIDByNick(target, targetID))
        {
            if (!isNotice)
                messagingService.notify(clientID, clientID, ":ircserv 401 " + senderNick + " " + target + " :No such nick/channel\r\n");
            return;
        }
        messagingService.notify(clientID, targetID, payload);
    }
}



void Dispatch::HandlePrivmsg(std::size_t clientID, const t_message &msg)
{
    sendToTarget(clientID, msg, false);
}

void Dispatch::HandleNotice(std::size_t clientID, const t_message &msg)
{
    sendToTarget(clientID, msg, true);
}

static std::vector<std::string> split(const std::string& str, char delim)
{
    std::vector<std::string> res;
    if (str.empty())
        return res;
    std::size_t start = 0;
    std::size_t end = str.find(delim);
    while (end != std::string::npos)
    {
        res.push_back(str.substr(start, end - start));
        start = end + 1;
        end = str.find(delim, start);
    }
    res.push_back(str.substr(start));
    return res;
}
//JOIN #chan,#Chna2

static bool validateChan(const std::string& name)
{
    if (name.empty() || Utils::isAllWhitespace(name))
        return false;
    if (name.size() > Config::CHANNEL_NAME_LIMIT)
        return false;
    if (name.at(0) != '#' && name.at(0) != '&')
        return false;
    if (name.find('\a') != std::string::npos)
        return false;
    if (name.find(',') != std::string::npos)
        return false;
    if (Utils::hasWhiteSpace(name))
        return false;
    if (name.size() < 2)
        return false;
    return true;
}

void Dispatch::HandleJoin(std::size_t clientID, const t_message &msg)
{
    Client &client = clientService.getClientByID(clientID);
    std::string nick = client.getNickName();

    if(msg.param.empty()||msg.param[0].empty())
    {
        messagingService.notify(clientID,clientID,":ircserv 461 " + nick + " JOIN :Not enough parameters\r\n");
        return;
    }
    std::vector<std::string> chans = split(msg.param[0],',');
    std::vector<std::string> keys;
    if(msg.param.size() > 1)
        keys = split(msg.param[1],',');
    for(size_t i = 0; i<chans.size();i++)
    {
        if (chans[i][0] != '#' && chans[i][0] != '&')
        {
            messagingService.notify(clientID, clientID, ":ircserv 476 " + nick + " " + chans[i] + " :Bad Channel Mask\r\n");
            continue;
        }
        if (!validateChan(chans[i]))
        {
            messagingService.notify(clientID, clientID, ":ircserv 403 " + nick + " " + chans[i] + " :No such channel\r\n");
            continue;
        }
        std::size_t chanID = channelService.getChannelID(chans[i]);
        if (chanID == 0)
        {
            channelService.addChannel(chans[i], "", clientID);
            chanID = channelService.getChannelID(chans[i]);
        }
        else
        {
            if(channelService.isSubscribed(chanID, clientID))
                continue;
            Channel &channy = channelService.getChannelByID(chanID);
            std::string key = (i < keys.size()) ? keys[i] : "";
            const std::string &modes = channy.getChannelModes();
            if(modes.find('i') != std::string::npos && !channelService.isInvited(chanID, clientID))
            {
                messagingService.notify(clientID,clientID,":ircserv 473 " + nick + " " + chans[i] + " :Cannot join channel (+i)\r\n");
                continue;
            }
            if(modes.find('k') != std::string::npos && key != channy.getChannelKey())
            {
                messagingService.notify(clientID,clientID,":ircserv 475 " + nick + " " + chans[i] + " :Cannot join channel (+k)\r\n");
                continue;
            }
            if(modes.find('l') != std::string::npos && channelService.getAllSubscribers(chanID).size() >= channy.getChannelLimit())
            {
                messagingService.notify(clientID,clientID,":ircserv 471 " + nick + " " + chans[i] + " :Cannot join channel (+l)\r\n");
                continue;
            }
            channelService.subscribe(chanID, clientID);
            channelService.unInvite(chanID, clientID);
            messagingService.broadcast(clientID, chanID, ":" + nick + "!" + client.getUserName() + "@" + client.getHostName() + " JOIN " + chans[i] + "\r\n");
        }
        std::string joinMsg = ":" + nick + "!" + client.getUserName() + "@" + client.getHostName() + " JOIN " + chans[i] + "\r\n";
        messagingService.notify(clientID, clientID, joinMsg);
        Channel &chan = channelService.getChannelByID(chanID);
        if(!chan.getChannelTopic().empty())
        {
            messagingService.notify(clientID,clientID,":ircserv 332 " + nick + " " + chans[i] + " :" + chan.getChannelTopic() + "\r\n");
        }
        const std::vector<std::size_t> &subs = channelService.getAllSubscribers(chanID);
        std::string namesList;

        for (std::size_t j = 0; j < subs.size(); ++j)
        {
            if (!namesList.empty())
                namesList += " ";
            if (channelService.isModerator(chanID, subs[j]))
                namesList += "@";
            namesList += clientService.getClientByID(subs[j]).getNickName();
        }
        messagingService.notify(clientID, clientID, ":ircserv 353 " + nick + " = " + chans[i] + " :" + namesList + "\r\n");
        messagingService.notify(clientID, clientID, ":ircserv 366 " + nick + " " + chans[i] + " :End of /NAMES list\r\n");  
    }

}

void Dispatch::HandlePart(std::size_t clientID, const t_message &msg)
{
    Client& client = clientService.getClientByID(clientID);
    std::string nick = client.getNickName();
    if(msg.param.empty() || msg.param[0].empty())
    {
        messagingService.notify(clientID,clientID,":ircserv 461 " + nick + " PART :Not enough parameters\r\n");
        return;
    }
    std::string reason;
    if(!msg.trail.empty())
        reason = msg.trail;
    else if(msg.param.size() > 1)
        reason = msg.param[1];
    std::vector<std::string> chans = split(msg.param[0], ',');
    for(size_t i = 0; i < chans.size(); i++)
    {
        std::size_t chanID = channelService.getChannelID(chans[i]);
        if(chanID == 0)
        {
            messagingService.notify(clientID,clientID,":ircserv 403 " + nick + " " + chans[i] + " :No such channel\r\n");
            continue;
        }
        if(!channelService.isSubscribed(chanID, clientID))
        {
            messagingService.notify(clientID,clientID,":ircserv 442 " + nick + " " + chans[i] + " :You're not on that channel\r\n");
            continue;
        }
        std::string partMsg = ":" + nick + "!" + client.getUserName() + "@" + client.getHostName() + " PART " + chans[i];
        if (!reason.empty())
            partMsg += " :" + reason;
        partMsg += "\r\n";
        messagingService.notify(clientID, clientID, partMsg);
        messagingService.broadcast(clientID, chanID, partMsg);
        channelService.removeModerator(chanID, clientID);
        channelService.unSubscribe(chanID, clientID);
    }
}

void Dispatch::HandleTopic(std::size_t clientID, const t_message &msg)
{
    Client& client = clientService.getClientByID(clientID);
    std::string nick = client.getNickName();
    if (msg.param.empty() || msg.param[0].empty())
    {
        messagingService.notify(clientID, clientID, ":ircserv 461 " + nick + " TOPIC :Not enough parameters\r\n");
        return;
    }
    std::size_t chanID = channelService.getChannelID(msg.param[0]);
    if(chanID == 0)
    {
        messagingService.notify(clientID,clientID,":ircserv 403 " + nick + " " + msg.param[0] + " :No such channel\r\n");
        return;
    }
    if(!channelService.isSubscribed(chanID, clientID))
    {
        messagingService.notify(clientID,clientID,":ircserv 442 " + nick + " " + msg.param[0] + " :You're not on that channel\r\n");
        return;
    }
    Channel &chan = channelService.getChannelByID(chanID);
    if(msg.trail.empty() && msg.param.size() < 2)
    {
        if(chan.getChannelTopic().empty())
        {
            messagingService.notify(clientID,clientID,":ircserv 331 " + nick + " " + msg.param[0] + " :No topic is set\r\n");
            return;
        }
        else
        {
            messagingService.notify(clientID,clientID,":ircserv 332 " + nick + " " + msg.param[0] + " :" + chan.getChannelTopic() + "\r\n");
            return;
        }
    }
    else
    {
        if(chan.getChannelModes().find('t') != std::string::npos && !channelService.isModerator(chanID, clientID))
        {
            messagingService.notify(clientID,clientID,":ircserv 482 " + nick + " " + msg.param[0] + " :You're not channel operator\r\n");
            return;
        }
    }
    std::string newTopic = !msg.trail.empty() ? msg.trail : msg.param[1];
    chan.setChannelTopic(newTopic);
    std::string topicMsg = ":" + nick + "!" + client.getUserName() + "@" + client.getHostName() + " TOPIC " + msg.param[0] + " :" + newTopic + "\r\n";
    messagingService.notify(clientID, clientID, topicMsg);
    messagingService.broadcast(clientID, chanID, topicMsg);
}

void Dispatch::HandleInvite(std::size_t clientID, const t_message &msg)
{
    Client &client = clientService.getClientByID(clientID);
    std::string nick = client.getNickName();
    if(msg.param.size() < 2 || msg.param[0].empty() || msg.param[1].empty())
    {
        messagingService.notify(clientID,clientID,":ircserv 461 " + nick + " INVITE :Not enough parameters\r\n");
        return;
    }
    std::size_t chanID = channelService.getChannelID(msg.param[1]);
    if(chanID == 0)
    {
        messagingService.notify(clientID,clientID,":ircserv 403 " + nick + " " + msg.param[1] + " :No such channel\r\n");
        return;
    }
    if(!channelService.isSubscribed(chanID, clientID))
    {
        messagingService.notify(clientID,clientID,":ircserv 442 " + nick + " " + msg.param[1] + " :You're not on that channel\r\n");
        return;
    }
    Channel &chan = channelService.getChannelByID(chanID);
    if(chan.getChannelModes().find('i') != std::string::npos && !channelService.isModerator(chanID, clientID))
    {
        messagingService.notify(clientID,clientID,":ircserv 482 " + nick + " " + msg.param[1] + " :You're not channel operator\r\n");
        return;
    }
    std::size_t targetID = 0;
    if(!clientService.getClientIDByNick(msg.param[0], targetID))
    {
        messagingService.notify(clientID,clientID,":ircserv 401 " + nick + " " + msg.param[0] + " :No such nick/channel\r\n");
        return;
    }
    if(channelService.isSubscribed(chanID, targetID))
    {
        messagingService.notify(clientID,clientID,":ircserv 443 " + nick + " " + msg.param[0] + " " + msg.param[1] + " :is already on channel\r\n");
        return;
    }
    channelService.invite(chanID, targetID);
    messagingService.notify(clientID, clientID, ":ircserv 341 " + nick + " " + msg.param[0] + " " + msg.param[1] + "\r\n");
    messagingService.notify(clientID, targetID, ":" + nick + "!" + client.getUserName() + "@" + client.getHostName() + " INVITE " + msg.param[0] + " :" + msg.param[1] + "\r\n");
}

void Dispatch::HandleKick(std::size_t clientID, const t_message &msg)
{
    Client& client = clientService.getClientByID(clientID);
    std::string nick = client.getNickName();
    if(msg.param.size() < 2 || msg.param[0].empty() || msg.param[1].empty())
    {
        messagingService.notify(clientID,clientID,":ircserv 461 " + nick + " KICK :Not enough parameters\r\n");
        return;
    }
    std::size_t chanID = channelService.getChannelID(msg.param[0]);
    if(chanID == 0)
    {
        messagingService.notify(clientID,clientID,":ircserv 403 " + nick + " " + msg.param[0] + " :No such channel\r\n");
        return;
    }
    if(!channelService.isSubscribed(chanID, clientID))
    {
        messagingService.notify(clientID,clientID,":ircserv 442 " + nick + " " + msg.param[0] + " :You're not on that channel\r\n");
        return;
    }
    if(!channelService.isModerator(chanID, clientID))
    {
        messagingService.notify(clientID,clientID,":ircserv 482 " + nick + " " + msg.param[0] + " :You're not channel operator\r\n");
        return;
    }
    std::string reason = !msg.trail.empty() ? msg.trail : (msg.param.size() > 2 ? msg.param[2] : nick);
    std::vector<std::string> targets = split(msg.param[1], ',');
    for(size_t i = 0; i < targets.size(); i++)
    {
        std::size_t targetID = 0;
        if(!clientService.getClientIDByNick(targets[i], targetID))
        {
            messagingService.notify(clientID,clientID,":ircserv 401 " + nick + " " + targets[i] + " :No such nick/channel\r\n");
            continue;
        }
        if(!channelService.isSubscribed(chanID, targetID))
        {
            messagingService.notify(clientID,clientID,":ircserv 441 " + nick + " " + targets[i] + " " + msg.param[0] + " :They aren't on that channel\r\n");
            continue;  
        }
        std::string kickMsg = ":" + nick + "!" + client.getUserName() + "@" + client.getHostName() + " KICK " + msg.param[0] + " " + targets[i] + " :" + reason + "\r\n";
        messagingService.notify(clientID, clientID, kickMsg);
        messagingService.broadcast(clientID, chanID, kickMsg);
        channelService.removeModerator(chanID, targetID);
        channelService.unSubscribe(chanID, targetID);
    }
}


static bool isPreRegCommand(const std::string &msg)
{
    return (msg == "CAP" || msg == "PASS" || msg == "NICK" ||
            msg == "USER" || msg == "PING" || msg == "QUIT");
}

bool Dispatch::execute(std::size_t clientID, const t_message &msg)
{
    _disconnectClient = false;
    if(!msg.valid || msg.command.empty() || !clientService.hasClient(clientID))
        return _disconnectClient;
    std::map<std::string, CommandHandler>::iterator it = _handlers.find(msg.command);
    if (it == _handlers.end())
    {
        Client &client = clientService.getClientByID(clientID);
        std::string target = getTarget(client);
        messagingService.notify(clientID, clientID, ":ircserv 421 " + target + " " + msg.command + " :Unknown command\r\n");
        return _disconnectClient;
    }
    Client &client = clientService.getClientByID(clientID);
    if (!client.isRegistered())
    {
        if(!isPreRegCommand(msg.command))
        {
            messagingService.notify(clientID, clientID, ":ircserv 451 * :You have not registered\r\n");
            return _disconnectClient;
        }
    }
    (this->*(it->second))(clientID, msg);
    return(_disconnectClient);
}
