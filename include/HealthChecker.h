#ifndef HEALTHCHECKER_H
#define HEALTHCHECKER_H

#include "ServerPool.h"
#include <atomic>

class HealthChecker
{
private:
    ServerPool& pool;
    int intervalSeconds;
    std::atomic<bool> running;

public:
    HealthChecker(ServerPool& poolRef, int intervalSeconds = 5);
    void start();
    void stop();
    bool checkServer(Server& server);
};

#endif // HEALTHCHECKER_H
