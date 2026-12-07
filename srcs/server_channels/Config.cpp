#include "Config.hpp"
#include "Utils.hpp"

// LOG COLORS 
const std::string Config::C_BLACK = "\033[1;30m";
const std::string Config::C_RED = "\033[1;31m";
const std::string Config::C_GREEN = "\033[1;32m";
const std::string Config::C_YELLOW = "\033[1;33m";
const std::string Config::C_BLUE = "\033[1;34m";
const std::string Config::C_WHITE = "\033[1;37m";
const std::string Config::C_RESET = "\033[0m";

// FRAMES SEPARATOR 
const std::string Config::FRAME_DELIMITER = "\r\n";
const std::string Config::CRLF = "\r\n";

// BOT
const std::string Config::BOT_NAME = "BOT-3334";
const std::string Config::WELCOME_MESSAGE = "Welcome we are happy to have you here." + Config::CRLF;
const std::string Config::GOODBYE_MESSAGE = "Goodbye it was a pleasure to have you here." + Config::CRLF;


//BUFFER
const std::string Config::BUFFER_EXHAUSTED_MESSAGE = "ERROR :Closing Link: Buffer limit exhausted." + Config::CRLF;

// CHANNEL
const std::string Config::CHANNEL_DEFAULT_KEY = "";
const std::string Config::CHANNEL_DEFAULT_MODES = "t";

//SERVER
std::string Config::SERVER_NAME = "ircserv";
const std::string Config::SERVER_UP_MESSAGE = "SERVER IS UP AND RUNNING ON PORT ";
const std::string Config::SERVER_DOWN_MESSAGE = "SERVER IS SHUTTING DOWN ...";
const std::string& Config::getServerName(void){return SERVER_NAME;}
void Config::setServerName(const std::string& value)
{
    if (Utils::startWith(value, "./"))
        SERVER_NAME = value.substr(2);
    else
        SERVER_NAME = value;
}

// ERROR MESSAGES 
const std::string Config::ENVALID = "Invalid arguments count.";
