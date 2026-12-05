#include "Exception.hpp"


Exception::Exception(const std::string& emsg):
emsg(emsg)
{}

Exception::~Exception() throw() {}

const std::string& Exception::whats(void) const throw() 
{
    return emsg;
}

const char * Exception::what(void) const throw() 
{
    return emsg.c_str();
}

