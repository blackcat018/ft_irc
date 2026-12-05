#include <iostream>
#include "PollfdManager.hpp"
#include "Pollfd.hpp"
#include "Logger.hpp"


PollfdManager::PollfdManager(){}
PollfdManager::~PollfdManager(){}





void PollfdManager::addToWaitingList(std::size_t fd)
{
    waitList.push_back(Pollfd::create(fd));
}

void PollfdManager::addToWatchList(std::size_t fd)
{
    watchList.push_back(Pollfd::create(fd));
}

struct pollfd * PollfdManager::pollToWatch(void)
{
    return watchList.data();
}


std::size_t PollfdManager::pollSize(void) const
{
    return watchList.size();
}


bool PollfdManager::ignore(int fd)
{
    std::vector<struct pollfd>::iterator it;
    for (it = watchList.begin(); it != watchList.end(); it++)
    {
        if (it->fd == fd)
        {
            it->fd = -1;
            return true;
        }
    }
    return false;
}


void PollfdManager::syncPoll(void)
{
    std::vector<struct pollfd>::iterator it = watchList.begin();

    while (it != watchList.end())
    {
        if (it->fd < 0)
            it = watchList.erase(it);
        else
            ++it;
    }

    if (!waitList.empty())
    {
        watchList.insert(watchList.begin(), waitList.begin(), waitList.end());
        waitList.clear();
    }
    Logger::getInstance().debug("{pollmanager} : poll synchronized successfuly.");
}



bool PollfdManager::removeEvent(int fd, short event)
{
    std::vector<struct pollfd>::iterator it;
    for (it = watchList.begin(); it != watchList.end(); it++)
    {
        if (it->fd == fd)
        {
            it->events &= ~event;
            return true;
        }
    }
    return false;
}

bool PollfdManager::addEvent(int fd, short event)
{
    std::vector<struct pollfd>::iterator it;
    for (it = watchList.begin(); it != watchList.end(); it++)
    {
        if (it->fd == fd)
        {
            it->events |= event;
            return true;
        }
    }
    return false;
}

