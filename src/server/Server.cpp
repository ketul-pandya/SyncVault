#include "Server.h"

#include "../common/Config.h"

#include <iostream>
#include <cstring>

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "ClientSession.h"

using namespace std;

Server::Server()
{
    serverSocket = -1;
}

bool Server::start()
{
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1)
    {
        cout << "Socket Creation Failed\n";
        return false;
    }

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(Config::SERVER_PORT);

    if (bind(serverSocket,
             (sockaddr*)&serverAddress,
             sizeof(serverAddress)) < 0)
    {
        cout << "Bind Failed\n";

        close(serverSocket);

        return false;
    }

    if (listen(serverSocket,
               Config::MAX_PENDING_CONNECTIONS) < 0)
    {
        cout << "Listen Failed\n";

        close(serverSocket);

        return false;
    }

    cout << "Server Listening On Port "
         << Config::SERVER_PORT
         << endl;

    while (true)
    {
        sockaddr_in clientAddress{};
        socklen_t clientLength = sizeof(clientAddress);

        int clientSocket = accept(
            serverSocket,
            (sockaddr*)&clientAddress,
            &clientLength);

        if (clientSocket < 0)
        {
            continue;
        }

        cout << "Client Connected\n";

workers.emplace_back(
    [clientSocket]()
    {
        ClientSession session(clientSocket);

        session.handleClient();
    });

workers.back().detach();
    }

    close(serverSocket);

    return true;
}