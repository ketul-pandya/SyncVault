#include "client/Client.h"

using namespace std;

int main()
{
    Client client;

    if (!client.start())
    {
        return 1;
    }

    return 0;
}