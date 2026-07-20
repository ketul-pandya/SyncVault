#include "ClientSession.h"

#include "../network/MessageReader.h"
#include "../common/ProtocolHandler.h"
#include "../transfer/FileReceiver.h"
#include "../transfer/FileSender.h"

#include <iostream>
#include <fstream>
#include <sys/socket.h>
#include <unistd.h>
#include "../common/Config.h"
#include "../sync/FileLockManager.h"
#include <mutex>
#include "../common/MetadataSerializer.h"
#include "../sync/DirectoryScanner.h"
#include "../sync/SyncManager.h"
#include <cstring>
#include <sstream>

using namespace std;

ClientSession::ClientSession(int socket)
{
    clientSocket = socket;
}

void ClientSession::handleClient()
{
MessageReader reader;

while (true)
{
    string message = reader.readLine(clientSocket);

    if (message.empty())
    {
        break;
    }

    cout << "Header : " << message << endl;

    ProtocolHandler parser;

    Request request = parser.parse(message);

    if (request.command == Command::UPLOAD)
    {
        string path =
            "storage/server_data/" +
            request.filename;

            cout << "Saving File At : " << path << endl;

        FileReceiver receiver;

        cout << "Saving to: " << path << endl;

        if (!receiver.open(path))
        {
            perror("open");

            cout << "Cannot Create File" << endl;

            close(clientSocket);

            return;
        }

bool success;

{
    lock_guard<mutex> lock(FileLockManager::fileMutex);

    success =
        receiver.receiveFile(
            clientSocket,
            request.fileSize);
}
        receiver.close();

        if (success)
        {
            cout << "Upload Completed : "
                 << request.filename
                 << endl;
        }
        else
        {
            cout << "Upload Failed\n";
        }
    }

    else if(request.command==Command::DOWNLOAD)
    {
        string path =
            "storage/server_data/" +
            request.filename;

        ifstream file(path, ios::binary | ios::ate);

        if(!file.is_open())
        {
            string response = "ERROR\n";

            send(clientSocket,
                response.c_str(),
                response.size(),
                0);
        }
        else
        {
            long long fileSize = file.tellg();

            file.close();

            string response =
                "OK " +
                request.filename +
                " " +
                to_string(fileSize) +
                "\n";

            send(
                clientSocket,
                response.c_str(),
                response.size(),
                0);

            FileSender sender;

            if (!sender.open(path))
            {
                close(clientSocket);
                return;
            }

            char buffer[Config::BUFFER_SIZE];

            while(!sender.isFinished())
            {
                lock_guard<mutex> lock(FileLockManager::fileMutex);

                while(!sender.isFinished())
                {
                    int bytesRead =
                        sender.readChunk(
                            buffer,
                            sizeof(buffer));

                    if(bytesRead > 0)
                    {
                        send(
                            clientSocket,
                            buffer,
                            bytesRead,
                            0);
                    }
                }
            }

            sender.close();

            cout << "Download Sent : "
                << request.filename
                << endl;
        }
    }

else if(request.command == Command::SYNC)
{
    cout << "SYNC request received\n";

    vector<FileMetadata> clientFiles;

    for(int i = 0; i < request.fileCount; i++)
    {
        string line = reader.readLine(clientSocket);

        stringstream ss(line);

        FileMetadata file;

        ss >> file.filename;
        ss >> file.size;
        ss >> file.lastModified;

        clientFiles.push_back(file);
    }

    DirectoryScanner scanner;

    vector<FileMetadata> serverFiles =
        scanner.scan("storage/server_data");

    SyncManager syncManager;

    vector<FileMetadata> uploadList =
        syncManager.getFilesToUpload(
            clientFiles,
            serverFiles);

    string header =
        "UPLOAD " +
        to_string(uploadList.size()) +
        "\n";

    send(
        clientSocket,
        header.c_str(),
        header.size(),
        0);

    for(const auto& file : uploadList)
    {
        string line =
            file.filename + "\n";

        send(
            clientSocket,
            line.c_str(),
            line.size(),
            0);
    }

    cout << "SYNC comparison completed\n";
}
}
    close(clientSocket);
}