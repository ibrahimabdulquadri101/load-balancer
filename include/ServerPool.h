#ifndef SERVERPOOL_H
#define SERVERPOOL_H
#include "Server.h"
#include <vector>
#include <mutex>

class ServerPool
{
private:
    std::vector<Server> servers;
    int currentIndex;
    std::mutex mtx;
public:
    ServerPool();
public:
    std::vector<Server> loadFromFile(const std::string& filePath);
    Server* getNextServer();
    void markDead (std::string host , int port);
    void markAlive (std::string host , int port);
    std::vector<Server> getAllServers();
    int getTotalServers();
    int getAliveCount();
};

#endif // SERVERPOOL_H