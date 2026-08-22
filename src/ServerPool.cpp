#include <iostream>
#include "ServerPool.h"
#include "Server.h"
#include <string>
#include <fstream>
#include <mutex>

ServerPool::ServerPool()
    : currentIndex(0)
{
}

std::vector<Server> ServerPool::loadFromFile(const std::string& filePath)
{
    servers.clear();
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open server file: " << filePath << std::endl;
        return servers;
    }

    std::string line;
    while (std::getline(file, line)) {
        size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) {
            std::cerr << "Invalid server entry (expected host:port): " << line << std::endl;
            continue;
        }

        std::string host = line.substr(0, colonPos);
        std::string portString = line.substr(colonPos + 1);

        try {
            int port = std::stoi(portString);

            Server server;
            server.host = host;
            server.port = port;
            server.isAlive = true;
            server.activeConnections = 0;
            server.totalRequestsHandled = 0;
            servers.push_back(server);
        } catch (const std::invalid_argument&) {
            std::cerr << "Invalid port value: " << portString << " in line: " << line << std::endl;
        } catch (const std::out_of_range&) {
            std::cerr << "Port value out of range: " << portString << " in line: " << line << std::endl;
        }
    }

    return servers;
}


Server* ServerPool::getNextServer()
{
    std::lock_guard<std::mutex> lock(mtx);

    if (servers.empty()) {
        return nullptr;
    }

    for (int offset = 0; offset < static_cast<int>(servers.size()); ++offset) {
        int index = (currentIndex + offset) % servers.size();
        if (servers[index].isAlive) {
            currentIndex = (index + 1) % servers.size();
            return &servers[index];
        }
    }

    return nullptr;
}

void ServerPool::markDead(std::string host, int port)
{
    std::lock_guard<std::mutex> lock(mtx);

    for (auto& server : servers) {
        if (server.host == host && server.port == port) {
            server.isAlive = false;
            break;
        }
    }
}

void ServerPool::markAlive(std::string host, int port)
{
    std::lock_guard<std::mutex> lock(mtx);

    for (auto& server : servers) {
        if (server.host == host && server.port == port) {
            server.isAlive = true;
            break;
        }
    }
}

std::vector<Server> ServerPool::getAllServers()
{
    std::lock_guard<std::mutex> lock(mtx);
    return servers;
}

int ServerPool::getTotalServers()
{
    std::lock_guard<std::mutex> lock(mtx);
    return static_cast<int>(servers.size());
}

int ServerPool::getAliveCount()
{
    std::lock_guard<std::mutex> lock(mtx);

    int aliveCount = 0;
    for (const auto& server : servers) {
        if (server.isAlive) {
            ++aliveCount;
        }
    }

    return aliveCount;
}