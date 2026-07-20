#include "MessageReader.h"

#include <sys/socket.h>

using namespace std;

string MessageReader::readLine(int socket)
{
    string line;

    char ch;

    while (true)
    {
        int bytes = recv(socket, &ch, 1, 0);

        if (bytes <= 0)
        {
            return "";
        }

        if (ch == '\n')
        {
            break;
        }

        line += ch;
    }

    return line;
}