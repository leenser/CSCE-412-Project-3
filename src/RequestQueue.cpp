#include "RequestQueue.h"

void RequestQueue::push(const Request& req) {
    queue.push(req);
}

Request RequestQueue::pop() {
    Request front = queue.front();
    queue.pop();
    return front;
}

bool RequestQueue::empty() const {
    return queue.empty();
}

int RequestQueue::size() const {
    return static_cast<int>(queue.size());
}