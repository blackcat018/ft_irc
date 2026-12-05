#ifndef BOT_HPP
#define BOT_HPP

#include <string>
#include <cstddef>

class Bot
{
    private:
        Bot();
        Bot(const Bot&);
        Bot& operator=(const Bot&);
        ~Bot();
    public:
        static Bot&      getInstance(void);
        void welcome(std::size_t clientID);
        void goodbye(std::size_t clientID);
        
};


#endif // BOT_HPP
