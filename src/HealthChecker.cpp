#include "HealthChecker.h"
#include "Server.h"
#include <thread>
#include <chrono>
#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>

HealthChecker::HealthChecker(ServerPool& poolRef, int interval)
    : pool(poolRef), intervalSeconds(interval), running(false)
{
}

bool HealthChecker::checkServer(Server& server)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        return false;
    }

    sockaddr_in backendAddress{};
    backendAddress.sin_family = AF_INET;
    backendAddress.sin_port = htons(server.port);

    if (inet_pton(AF_INET, server.host.c_str(), &backendAddress.sin_addr) != 1) {
        close(sock);
        return false;
    }

    bool alive = (connect(sock, reinterpret_cast<sockaddr*>(&backendAddress), sizeof(backendAddress)) == 0);
    close(sock);
    return alive;
}

void HealthChecker::start()
{
    running.store(true);
    std::thread([this]() {
        while (this->running.load()) {
            auto servers = pool.getAllServers();
            for (auto& s : servers) {
                bool alive = checkServer(s);
                if (alive && !s.isAlive) {
                    pool.markAlive(s.host, s.port);
                    std::cout << "server back online: " << s.host << ":" << s.port << std::endl;
                } else if (!alive && s.isAlive) {
                    pool.markDead(s.host, s.port);
                    std::cout << "server removed from pool: " << s.host << ":" << s.port << std::endl;
                }
            }
            std::this_thread::sleep_for(std::chrono::seconds(intervalSeconds));
        }
    }).detach();
}

void HealthChecker::stop()
{
    running.store(false);
}
