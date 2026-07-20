#pragma once

#include "../sync/FileMetadata.h"

#include <string>
#include <vector>

using namespace std;

class MetadataSerializer
{
public:

    string serialize(
        const vector<FileMetadata>& files);

    vector<FileMetadata> deserialize(
        const string& data);
};