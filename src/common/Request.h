#pragma once

#include <string>

using namespace std;

enum class Command
{
    UPLOAD,
    DOWNLOAD,
    SYNC,
    EXIT,
    INVALID
};

struct Request
{
    Command command = Command::INVALID;

    string filename;

    long long fileSize = 0;

    int fileCount = 0;
};