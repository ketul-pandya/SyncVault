#include "ProtocolHandler.h"

#include <sstream>

using namespace std;

Request ProtocolHandler::parse(const string& message)
{
    Request request;

    stringstream ss(message);

    string command;

    ss >> command;

    if(command == "UPLOAD")
    {
        request.command = Command::UPLOAD;

        ss >> request.filename;

        ss >> request.fileSize;
    }
else if(command=="DOWNLOAD")
{
    request.command = Command::DOWNLOAD;

    ss >> request.filename;
}
else if(command=="OK")
{
    request.command = Command::DOWNLOAD;

    ss >> request.filename;

    ss >> request.fileSize;
}
else if(command == "SYNC")
{
    request.command = Command::SYNC;

    ss >> request.fileCount;
}
    else if(command == "EXIT")
    {
        request.command = Command::EXIT;
    }
    else
    {
        request.command = Command::INVALID;
    }

    return request;
}