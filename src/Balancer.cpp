#include "Balancer.h"
#include "Proxy.h"
#include <iostream>
#include <thread>
#include <cstring>
#include <cerrno>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

Balancer* gBalancer = nullptr;

Balancer::Balancer()
    : pool(), healthChecker(pool, 5), listenPort(0), listenSocket(-1)
{
    gBalancer = this;
}

Balancer::~Balancer()
{
    shutdown();
}

void Balancer::init(const std::string& configPath, int port)
{
    pool.loadFromFile(configPath);

    listenPort = port;

    listenSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (listenSocket < 0) {
        std::cerr << "Failed to create listen socket: " << std::strerror(errno) << std::endl;
        return;
    }

    int opt = 1;
    setsockopt(listenSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(listenPort);

    if (bind(listenSocket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "Failed to bind: " << std::strerror(errno) << std::endl;
        close(listenSocket);
        listenSocket = -1;
        return;
    }

    if (listen(listenSocket, SOMAXCONN) < 0) {
        std::cerr << "listen() failed: " << std::strerror(errno) << std::endl;
        close(listenSocket);
        listenSocket = -1;
        return;
    }

    healthChecker.start();
}

ServerPool& Balancer::getPool()
{
    return pool;
}

void Balancer::run()
{
    if (listenSocket < 0) {
        std::cerr << "Listen socket not initialized." << std::endl;
        return;
    }

    std::cout << "Load balancer running on port " << listenPort << std::endl;

    while (true) {
        sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);
        int clientSock = accept(listenSocket, reinterpret_cast<sockaddr*>(&clientAddr), &clientLen);
        if (clientSock < 0) {
            std::cerr << "accept() failed: " << std::strerror(errno) << std::endl;
            continue;
        }

        Server* server = pool.getNextServer();
        if (server == nullptr) {
            const char* resp = "HTTP/1.1 503 Service Unavailable\r\nContent-Length: 19\r\n\r\nService Unavailable";
            send(clientSock, resp, std::strlen(resp), 0);
            close(clientSock);
            continue;
        }

        std::thread t(handleClient, clientSock, server);
        t.detach();
    }
}

void Balancer::shutdown()
{
    healthChecker.stop();
    if (listenSocket >= 0) {
        close(listenSocket);
        listenSocket = -1;
    }
    std::cout << "Shutting down" << std::endl;
}
