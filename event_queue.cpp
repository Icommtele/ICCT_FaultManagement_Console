#include "event_queue.h"

void EventQueue::push(const std::string &event)
{
    std::unique_lock<std::mutex> lock(m);
    q.push(event);
    cv.notify_one();
}

std::string EventQueue::pop()
{
    std::unique_lock<std::mutex> lock(m);

    while(q.empty())
        cv.wait(lock);

    std::string val = q.front();
    q.pop();
    return val;
}
