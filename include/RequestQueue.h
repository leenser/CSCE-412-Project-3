#ifndef REQUESTQUEUE_H
#define REQUESTQUEUE_H

#include <queue>
#include "Request.h"

/**
 * @file RequestQueue.h
 * @brief Declares the RequestQueue class used to manage queued requests.
 */

/**
 * @class RequestQueue
 * @brief Wraps a standard queue to manage Request objects.
 *
 * The RequestQueue provides basic queue operations such as
 * adding, removing, and checking the number of requests waiting
 * to be processed by the load balancer.
 */
class RequestQueue {
private:
    /**
     * @brief Standard queue container storing Request objects.
     */
    std::queue<Request> queue;

public:
    /**
     * @brief Adds a request to the queue.
     * @param req The Request to be added.
     */
    void push(const Request& req);

    /**
     * @brief Removes and returns the next request in the queue.
     * @return The next Request object.
     */
    Request pop();

    /**
     * @brief Checks if the queue is empty.
     * @return True if the queue contains no requests.
     */
    bool empty() const;

    /**
     * @brief Returns the number of requests currently in the queue.
     * @return The size of the queue.
     */
    int size() const;
};

#endif