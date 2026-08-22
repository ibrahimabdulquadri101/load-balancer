#include "CLI.h"
#include "Balancer.h"
#include <iostream>
#include <string>
#include <vector>

void printStats(ServerPool& pool)
{
    auto servers = pool.getAllServers();
    int total = pool.getTotalServers();
    int alive = pool.getAliveCount();
    int dead = total - alive;

    std::cout << "Total servers: " << total << std::endl;
    std::cout << "Alive: " << alive << "  Dead: " << dead << std::endl;

    for (const auto& s : servers) {
        std::cout << s.host << ":" << s.port << " -> totalRequests=" << s.totalRequestsHandled << std::endl;
    }
}

void runCLI(ServerPool& pool)
{
    std::string line;
    while (true) {
        if (!std::getline(std::cin, line)) {
            break;
        }
        if (line == ":stats") {
            printStats(pool);
        } else if (line == ":servers") {
            auto servers = pool.getAllServers();
            for (const auto& s : servers) {
                std::cout << s.host << ":" << s.port << " - " << (s.isAlive ? "alive" : "dead")
                          << " active=" << s.activeConnections << std::endl;
            }
        } else if (line == ":quit") {
            if (gBalancer) {
                gBalancer->shutdown();
            }
            break;
        }
    }
}
