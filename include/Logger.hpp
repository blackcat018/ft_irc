#ifndef LOGGER_HPP
#define LOGGER_HPP
#include <string>
#include "Config.hpp"

class Logger
{
    private:
        Logger();
        ~Logger();
        Logger(const Logger&);
        Logger& operator=(const Logger&);
        std::string  mapper(Level) const;
    public:
        static Logger&      getInstance(void);
        void                echo(const std::string&) const;
        void                log(Level, const std::string&) const;
        void                debug(const std::string&) const;
        void                info(const std::string&) const;
        void                warn(const std::string&) const;
        void                error(const std::string&) const;
};

#endif // LOGGER_HPP

