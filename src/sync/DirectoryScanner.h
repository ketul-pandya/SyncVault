#pragma once

#include "FileMetadata.h"

#include <vector>
#include <string>

using namespace std;

class DirectoryScanner
{
public:

    vector<FileMetadata> scan(
        const string& directory);
};