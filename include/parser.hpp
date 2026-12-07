#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <exception>

typedef struct s_message
{
    std::string prefix;
    std::string command;
    std::vector<std::string> param;
    std::string trail;
    bool valid;
}t_message; 

class parser
{
    private:
        parser();
        parser(const parser& cpy);
        parser& operator=(const parser& op);
    public:
        ~parser();
        //msg extraction
        std::vector<std::string> ExtractLines(std::string& buffer);
        //parser
        static t_message ParseLine(const std::string& buffer);
};
