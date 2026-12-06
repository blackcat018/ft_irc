#include <algorithm>
#include "BufferingService.hpp"
#include "Config.hpp"



BufferingService::BufferingService()
{}


BufferingService::~BufferingService()
{}



void BufferingService::cachRecv(std::size_t id, const std::string& data)
{
    std::map<std::size_t, std::string>::iterator it = inbuffs.find(id);

    if (it == inbuffs.end())
        inbuffs[id] = data;
    else
        inbuffs[id] += data;
}

void BufferingService::cachSend(std::size_t id, const std::string& data)
{
    std::map<std::size_t, std::string>::iterator it = outbuffs.find(id);

    if (it == outbuffs.end())
        outbuffs[id] = data;
    else
        outbuffs[id] += data;
}

void BufferingService::syncSendOffset(std::size_t id, std::size_t sent)
{
    if (sent == 0)
        return;
    std::map<std::size_t, std::string>::iterator it = outbuffs.find(id);
    if (it == outbuffs.end())
        return;
    std::string& toSend = it->second;
    toSend = toSend.erase(0, sent);
}



bool BufferingService::hasFrame(std::size_t id) const
{
    std::map<std::size_t, std::string>::const_iterator it = inbuffs.find(id);
    if (it == inbuffs.end())
        return false;
    return (it->second.find(Config::FRAME_DELIMITER) != std::string::npos);
}


std::string BufferingService::getNextRFrame(std::size_t id)
{
    std::map<std::size_t, std::string>::iterator it = inbuffs.find(id);
    if (it == inbuffs.end())
        return "";
    std::size_t offset = it->second.find(Config::FRAME_DELIMITER);
    std::string frame = it->second.substr(0, offset);
    it->second = it->second.substr(offset + Config::FRAME_DELIMITER.length());
    return frame;
}


bool BufferingService::destroyBuffering(std::size_t id)
{
    std::map<std::size_t, std::string>::iterator init = inbuffs.find(id);
    if (init != inbuffs.end())
        inbuffs.erase(init);
    std::map<std::size_t, std::string>::iterator ouit = outbuffs.find(id);
    if (ouit != outbuffs.end())
        outbuffs.erase(ouit);
    return true;
}


bool BufferingService::isBufferExhausted(std::size_t id) const
{
    std::map<std::size_t, std::string>::const_iterator it = inbuffs.find(id);
    if ( it == inbuffs.end())
        return false;
    const std::string& buffer = it->second;

    if (buffer.length() <  Config::BUFFER_CACH_LIMIT)
        return false;

    std::size_t offset = buffer.find(Config::FRAME_DELIMITER);
    if (offset == std::string::npos)
            return true;
    return offset > Config::BUFFER_CACH_LIMIT - Config::FRAME_DELIMITER.length();
}



bool BufferingService::hasCachToSend(std::size_t id) const
{
    std::map<std::size_t, std::string>::const_iterator it = outbuffs.find(id);
    if (it == outbuffs.end() || it->second.empty())
        return false;
    return true;
}
const std::string& BufferingService::pullCach(std::size_t id) const
{
    std::map<std::size_t, std::string>::const_iterator it = outbuffs.find(id);
    return it->second;
}

