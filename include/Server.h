#ifndef SERVER_H
#define SERVER_H
#include <string>
struct Server
{
    std::string host;
    int port;
    bool isAlive;
    int activeConnections;
    int totalRequestsHandled;
};

#endif // SERVER_H
