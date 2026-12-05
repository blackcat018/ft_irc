#ifndef EXCEPTION_HPP
#define EXCEPTION_HPP

#include <stdexcept>
#include <string>

class Exception : public std::exception
{
    private:
        std::string emsg;
    public:
        Exception(const std::string& emsg);
        virtual ~Exception() throw();
        virtual const std::string& whats(void) const throw();
        virtual const char * what(void) const throw();
};

#endif // SERVEREXCEPTION_HPP

