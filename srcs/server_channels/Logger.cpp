#include <iostream>
#include "Logger.hpp"
#include "Config.hpp"



Logger::Logger(){}
Logger::~Logger(){}

Logger& Logger::getInstance(void)
{
    static Logger instance;
    return instance;
}




std::string Logger::mapper(Level lvl) const
{
    switch (lvl)
    {
        case DEBUG:
            return Config::C_BLACK + "DEBUG" + Config::C_RESET;
        case INFO:
            return Config::C_BLUE + "INFO" + Config::C_RESET;
        case WARN:
            return Config::C_YELLOW + "WARN" + Config::C_RESET;
        case ERROR:
            return Config::C_RED + "ERROR" + Config::C_RESET;
        default:
            return Config::C_WHITE + "UNKNOWN" + Config::C_RESET;
    }
}



void Logger::log(Level lvl, const std::string& message) const
{

    std::ostream& os = lvl >= WARN ? std::cerr : std::cout;
    if (lvl < Config::LOG_LEVEL)
        return;
    os << "[" << mapper(lvl) << "] : " << message << std::endl;
}


void Logger::debug(const std::string& message) const
{
    log(DEBUG, message);
}


void Logger::info(const std::string& message) const
{
    log(INFO, message);
}


void Logger::warn(const std::string& message) const
{
    log(WARN, message);
}

void Logger::error(const std::string& message) const
{
    log(ERROR, message);
}



void Logger::echo(const std::string& feedback) const
{
    std::cout << Config::C_GREEN <<"[ECHO] : " << feedback << Config::C_RESET << std::endl;
}

