#include <iostream>
#include "LoadBalancer.h"
using namespace std;

int main() {
    int num_servers;
    int num_cycles;

    cout << "Enter number of servers: ";
    cin >> num_servers;

    cout << "Enter number of cycles: ";
    cin >> num_cycles;

    LoadBalancer balancer(num_servers, 25);
    balancer.run(num_cycles);
    return 0;
}