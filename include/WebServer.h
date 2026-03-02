#ifndef WEBSERVER_H
#define WEBSERVER_H

#include "Request.h"

/**
 * @file WebServer.h
 * @brief Declares the WebServer class used to process requests in the simulation.
 */

/**
 * @class WebServer
 * @brief Represents a single server that processes one request at a time.
 *
 * A WebServer can be either busy or idle. When assigned a request,
 * it processes the request over multiple clock cycles by decrementing
 * its remaining processing time until completion.
 */
class WebServer {
private:
    /**
     * @brief Indicates whether the server is currently processing a request.
     */
    bool busy;

    /**
     * @brief Remaining clock cycles needed to complete the current request.
     */
    int remainingTime;

    /**
     * @brief The request currently being processed.
     */
    Request currentRequest;

public:
    /**
     * @brief Constructs a WebServer instance.
     * @param serverId Identifier for the server (not currently stored).
     */
    WebServer(int serverId);

    /**
     * @brief Checks whether the server is currently busy.
     * @return True if the server is processing a request.
     */
    bool isBusy() const;

    /**
     * @brief Assigns a new request to the server.
     * @param req The request to process.
     */
    void assignRequest(const Request& req);

    /**
     * @brief Advances processing by one clock cycle.
     *
     * Decrements the remaining processing time if the server is busy.
     */
    void tick();

    /**
     * @brief Checks whether the current request has finished processing.
     * @return True if processing is complete.
     */
    bool isFinished() const;

    /**
     * @brief Returns the completed request.
     * @return The finished Request object.
     */
    Request getFinishedRequest();
};

#endif