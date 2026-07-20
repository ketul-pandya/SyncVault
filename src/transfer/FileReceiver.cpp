#include "FileReceiver.h"

#include "../common/Config.h"

#include <sys/socket.h>

using namespace std;

bool FileReceiver::open(const string& filePath)
{
    outputFile.open(filePath, ios::binary);

    return outputFile.is_open();
}

bool FileReceiver::receiveFile(int socket, long long fileSize)
{
    char buffer[Config::BUFFER_SIZE];

    long long totalReceived = 0;

    while (totalReceived < fileSize)
    {
        int bytesToRead = Config::BUFFER_SIZE;

        if (fileSize - totalReceived < Config::BUFFER_SIZE)
        {
            bytesToRead = fileSize - totalReceived;
        }

        int bytesReceived = recv(
            socket,
            buffer,
            bytesToRead,
            0);

        if (bytesReceived <= 0)
        {
            return false;
        }

        outputFile.write(buffer, bytesReceived);

        totalReceived += bytesReceived;
    }

    return true;
}

void FileReceiver::close()
{
    if (outputFile.is_open())
    {
        outputFile.close();
    }
}