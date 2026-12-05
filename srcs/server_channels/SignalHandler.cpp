
#include <csignal>
#include "SignalHandler.hpp"
#include "Logger.hpp"

bool SignalHandler::isSignaled = false;


SignalHandler::SignalHandler()
{
    signal(SIGINT, sigint);
    signal(SIGQUIT, sigquit);
    signal(SIGPIPE, sigpip);
}

SignalHandler::~SignalHandler()
{}


void SignalHandler::sigint(int sig)
{
    (void)sig;
    Logger::getInstance().debug("'SIGINT' signal received !");
    isSignaled = true;
}


void SignalHandler::sigquit(int sig)
{
    Logger::getInstance().debug("'SIGQUIT' signal received !");
    (void)sig;
    isSignaled = true;
}

void SignalHandler::sigpip(int sig)
{
    Logger::getInstance().debug("'SIGPIPE' signal received !");
    (void)sig;
    isSignaled = true;
}
