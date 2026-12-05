#ifndef POLLFDMANAGER_HPP
#define POLLFDMANAGER_HPP

#include <vector>
#include <poll.h>
#include <cstddef>


class PollfdManager
{
    private:
        std::vector<struct pollfd> watchList;
        std::vector<struct pollfd> waitList;
        PollfdManager(const PollfdManager&);
        PollfdManager& operator=(const PollfdManager&);
    public:
        PollfdManager();
        ~PollfdManager();
        void            addToWaitingList(std::size_t fd);
        void            addToWatchList(std::size_t fd);
        struct pollfd * pollToWatch(void);
        std::size_t     pollSize(void) const;
        void            syncPoll(void);
        bool            ignore(int fd);
        bool            removeEvent(int fd, short event);
        bool            addEvent(int fd, short event);
};



#endif // POLLFDMANAGER_HPP

