#include "SyncManager.h"

using namespace std;

vector<FileMetadata> SyncManager::getFilesToUpload(
        const vector<FileMetadata>& clientFiles,
        const vector<FileMetadata>& serverFiles)
{
    vector<FileMetadata> uploadList;

    for(const auto& clientFile : clientFiles)
    {
        bool found = false;

        for(const auto& serverFile : serverFiles)
        {
            if(clientFile.filename == serverFile.filename)
            {
                found = true;

                if(clientFile.size != serverFile.size)
                {
                    uploadList.push_back(clientFile);
                }

                break;
            }
        }

        if(!found)
        {
            uploadList.push_back(clientFile);
        }
    }

    return uploadList;
}