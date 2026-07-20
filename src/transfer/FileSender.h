#pragma once

#include <fstream>
#include <string>

using namespace std;

class FileSender
{
private:
    ifstream inputFile;

public:
    bool open(const string& filePath);

    int readChunk(char* buffer, int bufferSize);

    bool isFinished() const;

    void close();
};