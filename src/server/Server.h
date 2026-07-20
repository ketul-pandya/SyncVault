#pragma once

#include <thread>
#include <vector>

using namespace std;

class Server
{
private:
    int serverSocket;

    vector<thread> workers;

public:
    Server();

    bool start();
};