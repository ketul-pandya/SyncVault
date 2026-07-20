#include "server/Server.h"

using namespace std;

int main()
{
    Server server;

    if (!server.start())
    {
        return 1;
    }

    return 0;
}