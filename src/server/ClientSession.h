#pragma once

class ClientSession
{
private:
    int clientSocket;

public:
    explicit ClientSession(int socket);

    void handleClient();
};