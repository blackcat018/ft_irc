#include "Utils.hpp"
#include <cctype>


bool Utils::isAllWhitespace(const std::string& str)
{
    for (size_t i = 0; i < str.size(); i++)
        if (!std::isspace(static_cast<unsigned char>(str[i])))
            return false;
    return true;
}


bool Utils::isAllDigits(const std::string& str)
{
    for (size_t i = 0; i < str.size(); i++)
        if (!std::isdigit(static_cast<unsigned char>(str[i])))
            return false;
    return true;
}


bool Utils::isWithinPortRange(const std::string& str, std::size_t  max)
{
    std::size_t value = 0;
    for (std::size_t  i = 0; i < str.size(); i++)
    {
        value = value * 10 + str[i] - 48;
        if (value > max)
            return false;
    }
    return true;
}



int Utils::atoi(const std::string& number)
{
    std::size_t idx = 0;

    if (number.empty())
        return 0;

    while (idx < number.size() &&
           std::isspace(static_cast<unsigned char>(number[idx])))
        idx++;

    if (idx == number.size())
        return 0;

    int sign = 1;

    if (number[idx] == '-')
    {
        sign = -1;
        idx++;
    }
    else if (number[idx] == '+')
        idx++;

    unsigned long value = 0;

    unsigned long limit =
        (sign == -1) ? 2147483648UL : 2147483647UL;

    for (; idx < number.size(); idx++)
    {
        if (!std::isdigit(static_cast<unsigned char>(number[idx])))
            break;

        int digit = number[idx] - '0';

        if (value > (limit - digit) / 10)
        {
            if (sign == -1)
                return -2147483648;

            return 2147483647;
        }

        value = value * 10 + digit;
    }

    return static_cast<int>(value) * sign;
}

std::string Utils::itoa(int n)
{
    std::string s_num;
    bool        sign = n < 0;
    if (n == 0)
        return "0";
    while (n > 0)
    {
        s_num.insert(0, 1, static_cast<unsigned char>( n % 10 + 48));
        n /= 10;
    }
    return sign ? s_num.insert(0, 1, '-') : s_num;
}


bool Utils::hasWhiteSpace(const std::string& str)
{
    for (size_t i = 0; i < str.size(); i++)
        if (std::isspace(static_cast<unsigned char>(str[i])))
            return true;
    return false;
}

bool Utils::isNickSpecial(char c)
{
    return c == '[' || c == ']' || c == '\\' ||
           c == '`' || c == '_' || c == '^' ||
           c == '{' || c == '|' || c == '}';
}


bool Utils::startWith(const std::string& str, const std::string& prefix)
{
    if (str.length() < prefix.length())
        return false;
    return str.compare(0, prefix.length(), prefix) == 0;
}

bool Utils::endWith(const std::string& str, const std::string& suffix)
{
    if (str.length() < suffix.length())
        return false;
    return str.compare(str.length() - suffix.length(), suffix.length(), suffix) == 0;
}


std::string Utils::WrapWith(const std::string& str, const std::string& edges)
{
    return edges + str + edges;
}

std::string Utils::WrapWith(const std::string& str, const std::string& prefix, const std::string& suffix)
{
    return prefix + str + suffix;
}
