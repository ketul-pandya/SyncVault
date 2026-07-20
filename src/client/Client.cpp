#include "Client.h"

#include "../common/Config.h"
#include "../transfer/FileSender.h"

#include <iostream>
#include <sstream>
#include <fstream>
#include <cstring>

#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include "../transfer/FileReceiver.h"
#include "../common/ProtocolHandler.h"
#include "../network/MessageReader.h"
#include "../sync/DirectoryScanner.h"
#include "../sync/SyncManager.h"
#include "../common/MetadataSerializer.h"


using namespace std;

bool Client::start()
{
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1)
    {
        cout << "Socket Creation Failed\n";
        return false;
    }

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(Config::SERVER_PORT);

    inet_pton(
        AF_INET,
        Config::SERVER_IP,
        &serverAddress.sin_addr);

    if (connect(clientSocket,
                (sockaddr*)&serverAddress,
                sizeof(serverAddress)) < 0)
    {
        cout << "Connection Failed\n";

        close(clientSocket);

        return false;
    }

cout << "SyncVault Client\n";

while (true)
{
    cout << "\nSyncVault> ";

    string input;
    getline(cin, input);

    if (input.empty())
    {
        continue;
    }

    stringstream ss(input);

    string command;
    string filename;

    ss >> command;
    ss >> filename;

    if(command == "UPLOAD")
    {
        string path = "storage/client_data/" + filename;
        
        cout << "Looking for file: " << path << endl;

        ifstream file(path, ios::binary | ios::ate);

        if(!file.is_open())
        {
            cout << "File Not Found\n";

            close(clientSocket);

            return false;
        }

        long long fileSize = file.tellg();

        file.close();

        string header =
                "UPLOAD " +
                filename +
                " " +
                to_string(fileSize) +
                "\n";

        send(clientSocket,
            header.c_str(),
            header.size(),
            0);

        FileSender sender;

        sender.open(path);

        char buffer[Config::BUFFER_SIZE];

        while(!sender.isFinished())
        {
            int bytesRead =
                sender.readChunk(
                    buffer,
                    sizeof(buffer));

            if(bytesRead>0)
            {
                send(clientSocket,
                    buffer,
                    bytesRead,
                    0);
            }
        }

        sender.close();

        cout<<"Upload Finished"<<endl;
    }
    else if(command=="DOWNLOAD")
    {
        string header =
            "DOWNLOAD " +
            filename +
            "\n";

        send(clientSocket,
            header.c_str(),
            header.size(),
            0);

        MessageReader reader;

        string response = reader.readLine(clientSocket);

        cout << "Server : " << response << endl;

        ProtocolHandler parser;

        Request request = parser.parse(response);

        if(request.command != Command::INVALID)
        {
            string savePath =
                "storage/client_data/" +
                request.filename;

            FileReceiver receiver;

            if(!receiver.open(savePath))
            {
                cout << "Cannot Create File\n";

                close(clientSocket);

                return false;
            }

            receiver.receiveFile(
                clientSocket,
                request.fileSize);

            receiver.close();

            cout << "Download Finished\n";
        }
        else
        {
            cout << "Download Failed\n";
        }
    }

else if(command == "SYNC")
{
    DirectoryScanner scanner;

    vector<FileMetadata> clientFiles =
        scanner.scan("storage/client_data");

    string header =
        "SYNC " +
        to_string(clientFiles.size()) +
        "\n";

    send(
        clientSocket,
        header.c_str(),
        header.size(),
        0);

    for(const auto& file : clientFiles)
    {
        string line =
            file.filename + " " +
            to_string(file.size) + " " +
            to_string(file.lastModified) +
            "\n";

        send(
            clientSocket,
            line.c_str(),
            line.size(),
            0);
    }

    MessageReader reader;

    string response =
        reader.readLine(clientSocket);

    cout << "Server : " << response << endl;

    stringstream ss(response);

    string replyCommand;

    int uploadCount;

    ss >> replyCommand;

    ss >> uploadCount;

    for(int i = 0; i < uploadCount; i++)
    {
        string filenameToUpload =
            reader.readLine(clientSocket);

        cout << "Synchronizing : "
             << filenameToUpload
             << endl;

        string path =
            "storage/client_data/" +
            filenameToUpload;

        ifstream file(path, ios::binary | ios::ate);

        if(!file.is_open())
        {
            continue;
        }

        long long fileSize =
            file.tellg();

        file.close();

        string uploadHeader =
            "UPLOAD " +
            filenameToUpload +
            " " +
            to_string(fileSize) +
            "\n";

        send(
            clientSocket,
            uploadHeader.c_str(),
            uploadHeader.size(),
            0);

        FileSender sender;

        sender.open(path);

        char buffer[Config::BUFFER_SIZE];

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

        sender.close();

        cout << filenameToUpload
             << " synchronized.\n";
    }

    cout << "SYNC Finished\n";
}

    else if(command == "EXIT")
    {
        break;
    }

    else
    {
        cout << "Invalid Command" << endl;
    }
}

    close(clientSocket);

    return true;
}