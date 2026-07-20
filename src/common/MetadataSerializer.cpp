#include "MetadataSerializer.h"

#include <sstream>

using namespace std;

string MetadataSerializer::serialize(
    const vector<FileMetadata>& files)
{
    stringstream ss;

    ss << files.size() << '\n';

    for(const auto& file : files)
    {
        ss << file.filename << " "
           << file.size << " "
           << file.lastModified << '\n';
    }

    return ss.str();
}

vector<FileMetadata>
MetadataSerializer::deserialize(
    const string& data)
{
    vector<FileMetadata> files;

    stringstream ss(data);

    int count;

    ss >> count;

    for(int i=0;i<count;i++)
    {
        FileMetadata file;

        ss >> file.filename;

        ss >> file.size;

        ss >> file.lastModified;

        files.push_back(file);
    }

    return files;
}