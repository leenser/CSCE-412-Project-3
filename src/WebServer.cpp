#include "WebServer.h"

WebServer::WebServer(int serverId)
    : busy(false), remainingTime(0) {}

bool WebServer::isBusy() const {
    return busy;
}

void WebServer::assignRequest(const Request& req) {
    currentRequest = req;
    remainingTime = req.timeNeeded;
    busy = true;
}

void WebServer::tick() {
    if (busy) {
        remainingTime--;
        if (remainingTime <= 0) {
            busy = false;
        }
    }
}

bool WebServer::isFinished() const {
    return (!busy && remainingTime <= 0);
}

Request WebServer::getFinishedRequest() {
    return currentRequest;
}