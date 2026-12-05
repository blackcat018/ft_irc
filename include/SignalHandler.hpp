#ifndef SIGNALHANDLER_HPP
#define SIGNALHANDLER_HPP

class SignalHandler
{
    public:
        SignalHandler();
        ~SignalHandler();
        static bool isSignaled;
        static void sigint(int sig);
        static void sigquit(int sig);
        static void sigpip(int sig);
};

#endif // SIGNALHANDLER_HPP

