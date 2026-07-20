#pragma once

#include "FileMetadata.h"

#include <vector>

using namespace std;

class SyncManager
{
public:

    vector<FileMetadata> getFilesToUpload(
        const vector<FileMetadata>& clientFiles,
        const vector<FileMetadata>& serverFiles);
};