#ifndef BUFFERINGSERVICE_HPP
#define BUFFERINGSERVICE_HPP

#include <string>
#include <cstddef>
#include <map>

class BufferingService
{
    private:
        std::map<std::size_t, std::string> inbuffs;
        std::map<std::size_t, std::string> outbuffs;
        BufferingService(const BufferingService&);
        BufferingService& operator=(const BufferingService&);
    public:
        BufferingService();
        ~BufferingService();
        void    cachRecv(std::size_t, const std::string& data);
        void    cachSend(std::size_t, const std::string& data);
        std::string getNextRFrame(std::size_t id);
        bool    hasFrame(std::size_t id) const;
        void    syncSendOffset(std::size_t id, std::size_t sent);
        bool    destroyBuffering(std::size_t id);
        bool    isBufferExhausted(std::size_t id) const;
        bool    hasCachToSend(std::size_t id) const;
        const std::string& pullCach(std::size_t id) const;

};

#endif // BUFFERINGSERVICE_HPP

