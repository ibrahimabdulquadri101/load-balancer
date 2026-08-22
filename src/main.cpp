#include "Balancer.h"
#include "CLI.h"
#include <iostream>
#include <thread>

int main()
{
    Balancer balancer;
    balancer.init("config/server.txt", 8080);

    std::thread cliThread(runCLI, std::ref(balancer.getPool()));
    cliThread.detach();

    balancer.run();
    return 0;
}
