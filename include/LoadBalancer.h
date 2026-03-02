#ifndef LOADBALANCER_H
#define LOADBALANCER_H

#include <vector>
#include "WebServer.h"
#include "RequestQueue.h"
#include "Firewall.h"

/**
 * @file LoadBalancer.h
 * @brief Declares the LoadBalancer class responsible for managing servers and requests.
 */

/**
 * @class LoadBalancer
 * @brief Simulates a dynamic load balancer that distributes requests across web servers.
 *
 * The LoadBalancer maintains a queue of incoming requests and a collection
 * of web servers. It processes requests over discrete clock cycles and
 * dynamically scales the number of active servers based on queue size.
 */
class LoadBalancer {
private:
    /**
     * @brief Collection of dynamically allocated web servers.
     */
    std::vector<WebServer*> servers;

    /**
     * @brief Queue that stores incoming requests waiting to be processed.
     */
    RequestQueue requestQueue;

    /**
     * @brief Firewall used to block requests based on IP rules.
     */
    Firewall firewall;

    /**
     * @brief Current simulation clock cycle.
     */
    int currentCycle;

    /**
     * @brief Last cycle when scaling occurred.
     */
    int lastScaleCycle;

    /**
     * @brief Number of cycles to wait before allowing another scale action.
     */
    int restCycles;

    /**
     * @brief Total number of completed requests.
     */
    int totalCompleted;

    /**
     * @brief Total number of blocked requests.
     */
    int totalBlocked;

public:
    /**
     * @brief Constructs a LoadBalancer with an initial number of servers.
     * @param initialServers Number of servers to start with.
     * @param restTime Number of cycles to wait between scaling decisions.
     */
    LoadBalancer(int initialServers, int restTime);

    /**
     * @brief Destructor that deallocates dynamically created servers.
     */
    ~LoadBalancer();

    /**
     * @brief Generates a random request and adds it to the queue if not blocked.
     */
    void generateRandomRequest();

    /**
     * @brief Assigns queued requests to available web servers.
     */
    void dispatchRequests();

    /**
     * @brief Advances processing on all active servers by one clock cycle.
     */
    void tickServers();

    /**
     * @brief Adjusts the number of servers based on queue thresholds.
     */
    void scaleIfNeeded();

    /**
     * @brief Runs the load balancer simulation.
     * @param totalCycles Number of clock cycles to simulate.
     */
    void run(int totalCycles);

    /**
     * @brief Fills the queue with an initial set of requests.
     * @param multiplier Number of requests per server to initialize.
     */
    void fillInitialQueue(int multiplier);
};

#endif