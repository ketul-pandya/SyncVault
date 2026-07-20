#pragma once

#include <string>
#include <cstdint>
#include <cstddef>

using namespace std;

struct FileMetadata
{
    string filename;

    std::uintmax_t size;

    long long lastModified;
};