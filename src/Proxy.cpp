#include "Proxy.h"
#include "Server.h"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <mutex>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

namespace {
std::mutex gConnectionMutex;

bool sendAll(int socket, const char* data, ssize_t size)
{
    ssize_t totalSent = 0;
    while (totalSent < size) {
        ssize_t bytesSent = send(socket, data + totalSent, size - totalSent, 0);
        if (bytesSent <= 0) {
            return false;
        }
        totalSent += bytesSent;
    }
    return true;
}
} // namespace

void handleClient(int clientSocket, Server* server)
{
    if (clientSocket < 0 || server == nullptr) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(gConnectionMutex);
        server->activeConnections += 1;
    }

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        std::cerr << "Failed to create backend socket" << std::endl;
        {
            std::lock_guard<std::mutex> lock(gConnectionMutex);
            server->activeConnections -= 1;
        }
        close(clientSocket);
        return;
    }

    sockaddr_in backendAddress{};
    backendAddress.sin_family = AF_INET;
    backendAddress.sin_port = htons(server->port);

    if (inet_pton(AF_INET, server->host.c_str(), &backendAddress.sin_addr) != 1) {
        std::cerr << "Invalid backend address: " << server->host << std::endl;
        close(serverSocket);
        {
            std::lock_guard<std::mutex> lock(gConnectionMutex);
            server->activeConnections -= 1;
        }
        close(clientSocket);
        return;
    }

    if (connect(serverSocket, reinterpret_cast<sockaddr*>(&backendAddress), sizeof(backendAddress)) < 0) {
        std::cerr << "Failed to connect to backend " << server->host << ":" << server->port
                  << " (" << std::strerror(errno) << ")" << std::endl;
        close(serverSocket);
        {
            std::lock_guard<std::mutex> lock(gConnectionMutex);
            server->activeConnections -= 1;
        }
        close(clientSocket);
        return;
    }

    bool requestForwarded = forwardRequest(clientSocket, serverSocket);
    bool responseForwarded = forwardResponse(serverSocket, clientSocket);

    {
        std::lock_guard<std::mutex> lock(gConnectionMutex);
        server->activeConnections -= 1;
        server->totalRequestsHandled += 1;
    }

    (void)requestForwarded;
    (void)responseForwarded;
    close(serverSocket);
    close(clientSocket);
}

bool forwardRequest(int clientSocket, int serverSocket)
{
    char buffer[4096];

    while (true) {
        ssize_t bytesRead = recv(clientSocket, buffer, sizeof(buffer), 0);
        if (bytesRead == 0) {
            return true;
        }
        if (bytesRead < 0) {
            return false;
        }
        if (!sendAll(serverSocket, buffer, bytesRead)) {
            return false;
        }
    }
}

bool forwardResponse(int serverSocket, int clientSocket)
{
    char buffer[4096];

    while (true) {
        ssize_t bytesRead = recv(serverSocket, buffer, sizeof(buffer), 0);
        if (bytesRead == 0) {
            return true;
        }
        if (bytesRead < 0) {
            return false;
        }
        if (!sendAll(clientSocket, buffer, bytesRead)) {
            return false;
        }
    }
}