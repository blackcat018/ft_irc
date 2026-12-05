#ifndef VALIDATOR_HPP
#define VALIDATOR_HPP

#include <string>

class Validator
{
    private:
        Validator();
        Validator(const Validator&);
        Validator operator=(const Validator&);
        ~Validator();

    public:
        static void validatePassword(const std::string& password);
        static int  validatePort(const std::string& port);
        static int  validatePort(int port);
        static void validateChannelName(const std::string& name);
        static void validateChannelTopic(const std::string& name);

};

#endif // VALIDATOR_HPP

