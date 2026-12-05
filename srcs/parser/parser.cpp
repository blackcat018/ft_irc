#include "parser.hpp"

std::vector<std::string> parser::ExtractLines(std::string &buffer)
{
    std::vector<std::string> result;

    while(!buffer.empty())
    {
        size_t pos = buffer.find('\n');
        if(pos == std::string::npos)
            break;
        size_t line_end;
        if (pos > 0 && buffer[pos - 1] == '\r')
            line_end = pos - 1;
        else
            line_end = pos;
        std::string line = buffer.substr(0, line_end);
        buffer.erase(0, pos + 1);
        if (!line.empty())
            result.push_back(line);
    }
    return(result);
}

t_message parser::ParseLine(const std::string &line)
{
    size_t i = 0;
    t_message result ;

    while(i < line.size() && (line[i] == ' '))
        i++;
    if(i == line.size())
        throw std::runtime_error("Invalid message!");
    if(i < line.size() && line[i] == ':')
    {
        i++;
        while(i < line.size() && line[i] != ' ')
        {
            result.prefix.push_back(line[i]);
            i++;
        }
        if(result.prefix.empty())
             throw std::runtime_error("Invalid message!");
    }
    while(i < line.size() && (line[i] == ' '))
        i++;
    while(i < line.size() && line[i] != ' ')
    {
        result.command.push_back(std::toupper(static_cast<unsigned char>(line[i])));
        i++;
    }
    if(result.command.empty())
        throw std::runtime_error("Invalid message!");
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
                prm.push_back(std::toupper(static_cast<unsigned char>(line[i])));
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