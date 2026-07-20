#pragma once

#include <fstream>
#include <string>

using namespace std;

class FileReceiver
{
private:
    ofstream outputFile;

public:
    bool open(const string& filePath);

    bool receiveFile(int socket, long long fileSize);

    void close();
};