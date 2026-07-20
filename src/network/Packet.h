#pragma once

#include <string>

using namespace std;

struct Packet
{
    string command;

    string payload;
};

class PacketHandler
{
public:

    bool sendPacket(
        int socket,
        const string& command,
        const string& payload);

    bool receivePacket(
        int socket,
        Packet& packet);
};