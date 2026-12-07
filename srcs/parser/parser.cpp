#include "parser.hpp"

t_message parser::ParseLine(const std::string &line)
{
    size_t i = 0;
    t_message result;
    result.valid = false;

    while (i < line.size() && line[i] == ' ')
        i++;
    if (i == line.size())
        return result;
    if (line[i] == ':')
    {
        i++;
        while (i < line.size() && line[i] != ' ')
        {
            result.prefix.push_back(line[i]);
            i++;
        }
        if (result.prefix.empty())
            return result;
    }
    while (i < line.size() && line[i] == ' ')
        i++;
    while (i < line.size() && line[i] != ' ')
    {
        result.command.push_back(std::toupper(static_cast<unsigned char>(line[i])));
        i++;
    }
    if (result.command.empty())
        return result;
    result.valid = true;
    while(i < line.size() && (line[i] == ' '))
        i++;
    while(i < line.size())
    {
        if(i < line.size() && line[i] == ':')
            break;
        std::string prm;

        if(line[i] != ' ')
        {       
            while(i < line.size() && line[i] != ' ')
            {
                prm.push_back(((line[i])));
                i++;
            }
        }
        if(!prm.empty())
            result.param.push_back(prm);
        i++;
    }
    if(i < line.size() && line[i] == ':')
    {
        i++;
        while(i < line.size())
        {
            result.trail.push_back(line[i]);
            i++;
        }
    }
    return result;
}
