#ifndef CONFIH_HPP
#define CONFIH_HPP

#include <string>
#include <cstddef>


enum Level
{
    DEBUG,
    INFO,
    WARN,
    ERROR
};

class Config
{
    private:
        Config();
        Config(const Config&);
        Config& operator=(Config&);
        ~Config();
        static std::string          SERVER_NAME;
    public:
        static const enum Level     LOG_LEVEL = DEBUG;
        static const std::string    FRAME_DELIMITER;
        static const std::size_t    MAX_PORT_RANGE = 65535;
        static const std::size_t    BUFFER_DEFAULT_SIZE = 512;
        static const std::size_t    BUFFER_CACH_LIMIT = 512;
        static const std::size_t    USER_NICKNAME_LIMIT = 9;
        static const std::size_t    CHANNEL_NAME_LIMIT = 128;
        static const std::size_t    CHANNEL_TOPIC_LIMIT = 256;
        static const std::size_t    CHANNEL_DEFAULT_SUBSCRIBERS_LIMIT = 1024;
        static const std::string    CHANNEL_DEFAULT_KEY;
        static const std::string    CHANNEL_DEFAULT_MODES;
        static const std::size_t    CLIENT_NICKNAME_LIMIT = 9;
        static const std::string    C_BLACK;
        static const std::string    C_RED;
        static const std::string    C_GREEN;
        static const std::string    C_YELLOW;
        static const std::string    C_BLUE;
        static const std::string    C_WHITE;
        static const std::string    C_RESET;
        static const std::string    BOT_NAME;
        static const std::string    WELCOME_MESSAGE;
        static const std::string    GOODBYE_MESSAGE;
        static const std::string    BUFFER_EXHAUSTED_MESSAGE;
        static const std::string    CRLF;
        static const std::string    SERVER_UP_MESSAGE;
        static const std::string    SERVER_DOWN_MESSAGE;
        static const std::string&   getServerName(void);
        static void                 setServerName(const std::string&);
        static const std::string    ENVALID;
};


#endif // CONFIH_HPP

