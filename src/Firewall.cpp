#include "Firewall.h"
using namespace std;

void Firewall::addBlockedPrefix(const string& prefix) {
    blockedPrefixes.push_back(prefix);
}

bool Firewall::isBlocked(const string& ip) const {
    for (const auto& prefix : blockedPrefixes) {
        if (ip.find(prefix) == 0) {
            return true;
        }
    }
    return false;
}