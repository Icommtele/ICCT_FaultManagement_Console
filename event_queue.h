#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

#include <queue>
#include <string>
#include <mutex>
#include <condition_variable>

class EventQueue
{
private:
    std::queue<std::string> q;
    std::mutex m;
    std::condition_variable cv;

public:
    void push(const std::string &event);
    std::string pop();
};

#endif
