#include "DirectoryScanner.h"

#include <filesystem>

using namespace std;
namespace fs = filesystem;

vector<FileMetadata> DirectoryScanner::scan(
    const string& directory)
{
    vector<FileMetadata> files;

    for(const auto& entry : fs::directory_iterator(directory))
    {
        if(!entry.is_regular_file())
            continue;

        FileMetadata file;

        file.filename =
            entry.path().filename().string();

file.size = fs::file_size(entry.path());

file.lastModified =
    entry.last_write_time()
        .time_since_epoch()
        .count();

        files.push_back(file);
    }

    return files;
}