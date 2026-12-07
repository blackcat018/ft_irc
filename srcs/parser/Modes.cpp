#include "Dispatch.hpp"

static void sendChannelModes(std::size_t clientID, const std::string &nick,
                             Channel &chan, MessagingService &messaging)
{
    std::string rawModes = chan.getChannelModes();
    std::string modeArgs;

    for (std::size_t i = 0; i < rawModes.size(); ++i)
    {
        if (rawModes[i] == 'k')
            modeArgs += " " + chan.getChannelKey();
        else if (rawModes[i] == 'l')
        {
            std::ostringstream oss;
            oss << chan.getChannelLimit();
            modeArgs += " " + oss.str();
        }
    }
    messaging.notify(clientID, clientID, ":ircserv 324 " + nick + " "
        + chan.getChannelName() + " +" + rawModes + modeArgs + "\r\n");
}

static void applySimpleMode(t_modeCtx &ctx, char mode)
{
    std::string modes = ctx.chan.getChannelModes();
    if (ctx.adding)
    {
        if (modes.find(mode) == std::string::npos)
        {
            modes.push_back(mode);
            ctx.chan.setChannelModes(modes);
        }
        ctx.appliedModes += std::string("+") + mode;
    }
    else
    {
        std::size_t pos = modes.find(mode);
        if (pos != std::string::npos)
        {
            modes.erase(pos, 1);
            ctx.chan.setChannelModes(modes);
        }
        ctx.appliedModes += std::string("-") + mode;
    }
}

static void applyKeyMode(t_modeCtx &ctx)
{
    std::string modes = ctx.chan.getChannelModes();
    if (ctx.adding)
    {
        if (ctx.argIdx >= ctx.msg.param.size() || ctx.msg.param[ctx.argIdx].empty())
        {
            ctx.messaging.notify(ctx.clientID, ctx.clientID, ":ircserv 461 " + ctx.nick + " MODE :Not enough parameters\r\n");
            return;
        }
        std::string newKey = ctx.msg.param[ctx.argIdx++];
        ctx.chan.setChannelKey(newKey);
        if (modes.find('k') == std::string::npos)
        {
            modes.push_back('k');
            ctx.chan.setChannelModes(modes);
        }
        ctx.appliedModes += "+k";
        ctx.appliedArgs += " " + newKey;
    }
    else
    {
        if (ctx.argIdx < ctx.msg.param.size())
            ctx.argIdx++;
        std::size_t pos = modes.find('k');
        if (pos != std::string::npos)
        {
            modes.erase(pos, 1);
            ctx.chan.setChannelModes(modes);
        }
        ctx.chan.setChannelKey("");
        ctx.appliedModes += "-k";
    }
}

static void applyLimitMode(t_modeCtx &ctx)
{
    std::string modes = ctx.chan.getChannelModes();
    if (ctx.adding)
    {
        if (ctx.argIdx >= ctx.msg.param.size() || ctx.msg.param[ctx.argIdx].empty())
        {
            ctx.messaging.notify(ctx.clientID, ctx.clientID, ":ircserv 461 " + ctx.nick + " MODE :Not enough parameters\r\n");
            return;
        }
        std::string limitStr = ctx.msg.param[ctx.argIdx++];
        char *endPtr = NULL;
        long limitVal = std::strtol(limitStr.c_str(), &endPtr, 10);
        if (*endPtr != '\0')
        {
            ctx.messaging.notify(ctx.clientID, ctx.clientID, ":ircserv 461 " + ctx.nick + " MODE :Invalid limit parameter\r\n");
            return;
        }
        if (limitVal <= 0)
            return;
        ctx.chan.setChannelLimit(static_cast<std::size_t>(limitVal));
        if (modes.find('l') == std::string::npos)
        {
            modes.push_back('l');
            ctx.chan.setChannelModes(modes);
        }
        ctx.appliedModes += "+l";
        ctx.appliedArgs += " " + limitStr;
    }
    else
    {
        std::size_t pos = modes.find('l');
        if (pos != std::string::npos)
        {
            modes.erase(pos, 1);
            ctx.chan.setChannelModes(modes);
        }
        ctx.chan.setChannelLimit(0);
        ctx.appliedModes += "-l";
    }
}

static void applyOpMode(t_modeCtx &ctx)
{
    if (ctx.argIdx >= ctx.msg.param.size() || ctx.msg.param[ctx.argIdx].empty())
    {
        ctx.messaging.notify(ctx.clientID, ctx.clientID, ":ircserv 461 " + ctx.nick + " MODE :Not enough parameters\r\n");
        return;
    }
    std::string targetNick = ctx.msg.param[ctx.argIdx++];
    std::size_t targetID = 0;
    if (!ctx.clients.getClientIDByNick(targetNick, targetID))
    {
        ctx.messaging.notify(ctx.clientID, ctx.clientID, ":ircserv 401 " + ctx.nick + " " + targetNick + " :No such nick/channel\r\n");
        return;
    }
    if (!ctx.channels.isSubscribed(ctx.chanID, targetID))
    {
        ctx.messaging.notify(ctx.clientID, ctx.clientID, ":ircserv 441 " + ctx.nick + " " + targetNick + " " + ctx.msg.param[0] + " :They aren't on that channel\r\n");
        return;
    }
    if (ctx.adding)
        ctx.channels.addModerator(ctx.chanID, targetID);
    else
        ctx.channels.removeModerator(ctx.chanID, targetID);
    ctx.appliedModes += ctx.adding ? "+o" : "-o";
    ctx.appliedArgs += " " + targetNick;
}

void Dispatch::HandleMode(std::size_t clientID, const t_message &msg)
{
    Client &client = clientService.getClientByID(clientID);
    std::string nick = client.getNickName();

    if (msg.param.empty() || msg.param[0].empty())
        return (void)messagingService.notify(clientID, clientID, ":ircserv 461 " + nick + " MODE :Not enough parameters\r\n");
    if (msg.param[0][0] != '#' && msg.param[0][0] != '&')
    {
        if (msg.param[0] != nick)
            messagingService.notify(clientID, clientID, ":ircserv 403 " + nick + " " + msg.param[0] + " :No such channel\r\n");
        return;
    }
    std::size_t chanID = channelService.getChannelID(msg.param[0]);
    if (chanID == 0)
        return (void)messagingService.notify(clientID, clientID, ":ircserv 403 " + nick + " " + msg.param[0] + " :No such channel\r\n");
    if (!channelService.isSubscribed(chanID, clientID))
        return (void)messagingService.notify(clientID, clientID, ":ircserv 442 " + nick + " " + msg.param[0] + " :You're not on that channel\r\n");

    Channel &chan = channelService.getChannelByID(chanID);
    if (msg.param.size() == 1)
        return sendChannelModes(clientID, nick, chan, messagingService);
    if (!channelService.isModerator(chanID, clientID))
        return (void)messagingService.notify(clientID, clientID, ":ircserv 482 " + nick + " " + msg.param[0] + " :You're not channel operator\r\n");

    t_modeCtx ctx(clientID, chanID, nick, msg, chan, channelService, clientService, messagingService);
    for (std::size_t i = 0; i < msg.param[1].size(); ++i)
    {
        char c = msg.param[1][i];
        if (c == '+' || c == '-')
            ctx.adding = (c == '+');
        else if (c == 'i' || c == 't')
            applySimpleMode(ctx, c);
        else if (c == 'k')
            applyKeyMode(ctx);
        else if (c == 'l')
            applyLimitMode(ctx);
        else if (c == 'o')
            applyOpMode(ctx);
        else
            messagingService.notify(clientID, clientID, ":ircserv 472 " + nick + " " + std::string(1, c) + " :is unknown mode char to me\r\n");
    }
    if (!ctx.appliedModes.empty())
    {
        std::string modeMsg = ":" + nick + "!" + client.getUserName() + "@" + client.getHostName()
            + " MODE " + msg.param[0] + " " + ctx.appliedModes + ctx.appliedArgs + "\r\n";
        messagingService.notify(clientID, clientID, modeMsg);
        messagingService.broadcast(clientID, chanID, modeMsg);
    }
}
