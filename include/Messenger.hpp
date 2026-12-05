#ifndef MESSENGER_HPP
#define MESSENGER_HPP

#include <string>
#include <cstddef>
#include <vector>

class Messenger
{
    Messenger();
    Messenger(const Messenger&);
    Messenger& operator=(const Messenger&);
    ~Messenger();
    public:
        static Messenger& getInstance(void);
        std::size_t sendMessage(std::size_t receiverID, const std::string& message) const;
};


#endif // MESSENGER_HPP

