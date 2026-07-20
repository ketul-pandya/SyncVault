#include "Packet.h"

#include <sys/socket.h>
#include <unistd.h>

#include <sstream>

using namespace std;

bool PacketHandler::sendPacket(
    int socket,
    const string& command,
    const string& payload)
{
    string header =
        command + " " +
        to_string(payload.size()) +
        "\n";

    if(send(socket,
            header.c_str(),
            header.size(),
            0) <= 0)
    {
        return false;
    }

    long long totalSent = 0;

    while(totalSent < payload.size())
    {
        int bytesSent =
            send(
                socket,
                payload.data() + totalSent,
                payload.size() - totalSent,
                0);

        if(bytesSent <= 0)
        {
            return false;
        }

        totalSent += bytesSent;
    }

    return true;
}

bool PacketHandler::receivePacket(
    int socket,
    Packet& packet)
{
    string header;

    char ch;

    while(true)
    {
        int bytes =
            recv(socket,
                 &ch,
                 1,
                 0);

        if(bytes <= 0)
            return false;

        if(ch == '\n')
            break;

        header += ch;
    }

    stringstream ss(header);

    long long payloadSize;

    ss >> packet.command;

    ss >> payloadSize;

    packet.payload.resize(payloadSize);

    long long totalReceived = 0;

    while(totalReceived < payloadSize)
    {
        int bytes =
            recv(
                socket,
                &packet.payload[totalReceived],
                payloadSize - totalReceived,
                0);

        if(bytes <= 0)
            return false;

        totalReceived += bytes;
    }

    return true;
}