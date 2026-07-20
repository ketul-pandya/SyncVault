#include "FileSender.h"

using namespace std;

bool FileSender::open(const string& filePath)
{
    inputFile.open(filePath, ios::binary);

    return inputFile.is_open();
}

int FileSender::readChunk(char* buffer, int bufferSize)
{
    inputFile.read(buffer, bufferSize);

    return static_cast<int>(inputFile.gcount());
}

bool FileSender::isFinished() const
{
    return inputFile.eof();
}

void FileSender::close()
{
    if(inputFile.is_open())
    {
        inputFile.close();
    }
}