#include "LoadBalancer.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <fstream>
#include <climits>
using namespace std;

static int totalScaleUps = 0;
static int totalScaleDowns = 0;
static int startingQueueSize = 0;
static std::ofstream logFile;

static int minProcessingP = INT_MAX;
static int maxProcessingP = 0;
static int minProcessingS = INT_MAX;
static int maxProcessingS = 0;

LoadBalancer::LoadBalancer(int initialServers, int restTime)
    : currentCycle(0), lastScaleCycle(0),
      restCycles(restTime), totalCompleted(0),
      totalBlocked(0) {

    for (int i = 0; i < initialServers; ++i) {
        servers.push_back(new WebServer(i));
    }

     srand(static_cast<unsigned>( time(nullptr)));

    firewall.addBlockedPrefix("192.168.");
    fillInitialQueue(100);
    startingQueueSize = requestQueue.size();
}

LoadBalancer::~LoadBalancer() {
    for (auto server : servers) {
        delete server;
    }
}
void LoadBalancer::generateRandomRequest() {
    int chance = rand() % 100;

    if (chance < 35) { // 35 percent chance per cycle
        Request req;
        req.id = currentCycle;
        req.IPAddressIn =  to_string(rand() % 256) + "." +
                    to_string(rand() % 256) + "." +
                    to_string(rand() % 256) + "." +
                    to_string(rand() % 256);

        req.IPAddressOut = "8.8.8.8";
        req.jobType = (rand() % 2 == 0) ? 'P' : 'S';
        req.timeNeeded = (req.jobType == 'P') ? (rand() % 10 + 2)
                                                : (rand() % 15 + 5);
        req.createdCycle = currentCycle;

        if (req.jobType == 'P') {
            if (req.timeNeeded < minProcessingP) minProcessingP = req.timeNeeded;
            if (req.timeNeeded > maxProcessingP) maxProcessingP = req.timeNeeded;
        } else {
            if (req.timeNeeded < minProcessingS) minProcessingS = req.timeNeeded;
            if (req.timeNeeded > maxProcessingS) maxProcessingS = req.timeNeeded;
        }

        if (!firewall.isBlocked(req.IPAddressIn)) {
            requestQueue.push(req);
        } else {
            totalBlocked++;
        }
    }
}
void LoadBalancer::tickServers() {
    for (auto server : servers) {
        bool wasBusy = server->isBusy();
        server->tick();

        if (wasBusy && !server->isBusy()) {
            totalCompleted++;
        }
    }
}
void LoadBalancer::dispatchRequests() {
    for (auto server : servers) {
        if (!server->isBusy() && !requestQueue.empty()) {
            Request req = requestQueue.pop();
            server->assignRequest(req);
        }
    }
}

void LoadBalancer::fillInitialQueue(int multiplier) {
    int initialSize = servers.size() * multiplier;

    for (int i = 0; i < initialSize; ++i) {
        Request req;
        req.id = i;
        req.IPAddressIn = "10.0.0." +  to_string(i % 255);
        req.IPAddressOut = "8.8.8.8";
        req.jobType = 'P';
        req.timeNeeded = rand() % 10 + 5;
        req.createdCycle = 0;

        requestQueue.push(req);
    }
}

void LoadBalancer::scaleIfNeeded() {

    if (currentCycle - lastScaleCycle < restCycles) {
        return;
    }

    int serverCount = servers.size();
    int queueSize = requestQueue.size();

    if (queueSize > 80 * serverCount) {
        servers.push_back(new WebServer(serverCount));
        lastScaleCycle = currentCycle;
        totalScaleUps++;
         logFile << "Added Server at " << currentCycle << "\n";
         cout << "Added Server at " << currentCycle << "\n";
    }
    else if (queueSize < 50 * serverCount && serverCount > 1) {
        delete servers.back();
        servers.pop_back();
        lastScaleCycle = currentCycle;
        totalScaleDowns++;
         logFile << "Removed Server at " << currentCycle << "\n";
         cout << "Removed Server at " << currentCycle << "\n";
    }
}
void LoadBalancer::run(int totalCycles) {

    logFile.open("loadbalancer.log");

    for (currentCycle = 1; currentCycle <= totalCycles; ++currentCycle) {
        tickServers();
        dispatchRequests();
        generateRandomRequest();
        scaleIfNeeded();
        if (currentCycle % 1000 == 0) {
             logFile << "At Cycle " << currentCycle
                      << " | Servers: " << servers.size()
                      << " | Queue: " << requestQueue.size()
                      << "\n";
             cout << "At Cycle " << currentCycle
                  << " | Servers: " << servers.size()
                  << " | Queue: " << requestQueue.size()
                  << "\n";
        }
    }

     logFile << "\n--Summary--\n";
     cout << "\n--Summary--\n";
     logFile << "Starting Queue Size: " << startingQueueSize << "\n";
     cout << "Starting Queue Size: " << startingQueueSize << "\n";
     logFile << "Ending Queue Size: " << requestQueue.size() << "\n";
     cout << "Ending Queue Size: " << requestQueue.size() << "\n";
     logFile << "Total Completed: " << totalCompleted << "\n";
     cout << "Total Completed: " << totalCompleted << "\n";
     logFile << "Total Blocked: " << totalBlocked << "\n";
     cout << "Total Blocked: " << totalBlocked << "\n";
     logFile << "Scale Ups: " << totalScaleUps << "\n";
     cout << "Scale Ups: " << totalScaleUps << "\n";
     logFile << "Scale Downs: " << totalScaleDowns << "\n";
     cout << "Scale Downs: " << totalScaleDowns << "\n";
     logFile << "Final Servers: " << servers.size() << "\n";
     cout << "Final Servers: " << servers.size() << "\n";
     logFile << "Processing Time Range (P): " << minProcessingP << "-" << maxProcessingP << "\n";
     cout << "Processing Time Range (P): " << minProcessingP << "-" << maxProcessingP << "\n";
     logFile << "Streaming Time Range (S): " << minProcessingS << "-" << maxProcessingS << "\n";
     cout << "Streaming Time Range (S): " << minProcessingS << "-" << maxProcessingS << "\n";

     logFile.close();
}