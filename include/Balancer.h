#ifndef BALANCER_H
#define BALANCER_H

#include "ServerPool.h"
#include "HealthChecker.h"
#include <string>

class Balancer
{
private:
    ServerPool pool;
    HealthChecker healthChecker;
    int listenPort;
    int listenSocket;

public:
    Balancer();
    ~Balancer();

    void init(const std::string& configPath, int port);
    void run();
    void shutdown();
    ServerPool& getPool();
};

extern Balancer* gBalancer;

#endif // BALANCER_H
