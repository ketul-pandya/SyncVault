cmake_minimum_required(VERSION 3.16)

project(SyncVault)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#
# Server Executable
#

add_executable(

    sync_server

    src/server_main.cpp

    src/server/Server.cpp
    src/server/ClientSession.cpp

    src/common/ProtocolHandler.cpp

    src/network/MessageReader.cpp

    src/transfer/FileSender.cpp
    src/transfer/FileReceiver.cpp
    src/sync/FileLockManager.cpp
    src/sync/DirectoryScanner.cpp
    src/sync/SyncManager.cpp
    src/common/MetadataSerializer.cpp
    src/network/Packet.cpp
)

#
# Client Executable
#

add_executable(

    sync_client

    src/client_main.cpp

    src/client/Client.cpp

    src/common/ProtocolHandler.cpp

    src/transfer/FileSender.cpp
    src/transfer/FileReceiver.cpp
    src/network/MessageReader.cpp
    src/sync/DirectoryScanner.cpp
    src/sync/SyncManager.cpp
    src/common/MetadataSerializer.cpp
    src/network/Packet.cpp
)