#ifndef REQUEST_H
#define REQUEST_H

#include <string>

/**
 * @file Request.h
 * @brief Defines the Request structure used in the load balancer simulation.
 */

/**
 * @struct Request
 * @brief Represents a single web request in the simulation.
 *
 * A Request contains information about the incoming and outgoing IP
 * addresses, the required processing time, the job type, and the
 * cycle in which it was created.
 */
struct Request {

    /**
     * @brief Unique identifier for the request.
     */
    int id;

    /**
     * @brief Incoming IP address of the request.
     */
    std::string IPAddressIn;

    /**
     * @brief Destination IP address for the response.
     */
    std::string IPAddressOut;

    /**
     * @brief Number of clock cycles required to process the request.
     */
    int timeNeeded;

    /**
     * @brief Type of job ('P' for processing, 'S' for streaming).
     */
    char jobType;

    /**
     * @brief Clock cycle when the request was created.
     */
    int createdCycle;
};

#endif