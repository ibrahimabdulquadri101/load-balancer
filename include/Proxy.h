#ifndef PROXY_H
#define PROXY_H
#include "Server.h"

void handleClient(int clientSocket , Server* server);
bool forwardRequest(int clientSocket , int serverSocket);
bool forwardResponse(int serverSocket, int clientSocket);

#endif