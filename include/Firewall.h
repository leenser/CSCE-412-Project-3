#ifndef FIREWALL_H
#define FIREWALL_H

#include <vector>
#include <string>

/**
 * @file Firewall.h
 * @brief Declares the Firewall class used to block incoming requests based on IP prefixes.
 */

/**
 * @class Firewall
 * @brief Represents a simple firewall that blocks requests using IP prefix matching.
 *
 * The Firewall stores a list of blocked IP prefixes. When a request arrives,
 * the IP address is checked against the stored prefixes. If the IP begins
 * with a blocked prefix, the request is rejected.
 */
class Firewall {
private:
    /**
     * @brief List of blocked IP prefixes.
     *
     * Each prefix represents the starting portion of an IP address
     * that should be blocked. For example, "192.168." would block
     * all IPs beginning with that prefix.
     */
    std::vector<std::string> blockedPrefixes;

public:
    /**
     * @brief Adds a blocked IP prefix to the firewall.
     * @param prefix The IP prefix to block.
     */
    void addBlockedPrefix(const std::string& prefix);

    /**
     * @brief Checks whether an IP address is blocked.
     * @param ip The IP address to check.
     * @return True if the IP matches a blocked prefix, false otherwise.
     */
    bool isBlocked(const std::string& ip) const;
};

#endif