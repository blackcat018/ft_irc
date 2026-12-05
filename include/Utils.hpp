#ifndef UTILS_HPP
#define UTILS_HPP

#include <string>

class Utils
{
    public:
        static bool isAllWhitespace(const std::string& str);
        static bool isAllDigits(const std::string& str);
        static bool isWithinPortRange(const std::string& str, std::size_t  max);
        static int  atoi(const std::string& number);
        static std::string  itoa(int number);
        static bool hasWhiteSpace(const std::string& str);

};


#endif // UTILS_HPP

