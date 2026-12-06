#ifndef CHANNEL_HPP
#define CHANNEL_HPP

#include <string>
#include <cstddef>

class Channel
{
    private:
        std::string name;
        std::string topic;
        std::string key;
        std::size_t limit;
        std::string modes;
        Channel(const Channel&);
        Channel& operator=(const Channel&);
    public:
        Channel(const std::string& name, const std::string& topic);
        Channel(const std::string& name, const std::string& topic, const std::string& key, std::size_t limit, const std::string& modes);
        ~Channel();
        const std::string& getChannelName(void) const;
        const std::string& getChannelTopic(void) const;
        const std::string& getChannelKey(void) const;
        std::size_t getChannelLimit(void) const;
        const std::string& getChannelModes(void) const;

        void setChannelName(const std::string& );
        void setChannelTopic(const std::string&);
        void setChannelKey(const std::string&);
        void setChannelLimit(std::size_t);
        void setChannelModes(const std::string&);

};

#endif //CHANNEL_HPP

