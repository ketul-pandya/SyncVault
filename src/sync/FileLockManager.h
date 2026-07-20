#pragma once

#include <mutex>

class FileLockManager
{
public:
    static std::mutex fileMutex;
};