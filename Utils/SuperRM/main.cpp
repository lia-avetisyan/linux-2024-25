#include <iostream>
#include <filesystem>
#include <fstream>
#include <vector>
#include <cstring>

void overwriteAndRemoveFile(const std::filesystem::path& path, bool showDetails) {

    std::ofstream file(path, std::ios::binary);
    if (file) {
        file.seekp(0, std::ios::end);
        std::streamsize size = file.tellp();
        file.seekp(0, std::ios::beg);
        file.write(std::string(size, '\0').c_str(), size);
        file.close();


        if (showDetails) {
            std::cout << "Removing file: " << path << std::endl;
        }
        std::filesystem::remove(path);
    } else {
        std::cerr << "Error opening file: " << path << std::endl;
    }
}

int main(int argc, char* argv[]) {
    bool showDetails = false;
    std::vector<std::string> filesToRemove;


    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-v") == 0) {
            showDetails = true;
        } else {
            filesToRemove.push_back(argv[i]);
        }
    }


    for (const auto& filePath : filesToRemove) {
        std::filesystem::path path(filePath);
        overwriteAndRemoveFile(path, showDetails);
    }

    return 0;
}
