#pragma once

#include "Request.h"

#include <string>

using namespace std;

class ProtocolHandler
{
public:
    Request parse(const string& message);
};