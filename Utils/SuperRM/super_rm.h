#pragma once

#include <iostream>
#include <fstream>
#include <filesystem>
#include <vector>
#include <cstring>



class SuperRM {
public:

    static void overwriteAndRemoveFile(const std::filesystem::path& filePath, bool showDetails) {
        if (std::filesystem::exists(filePath)) {
            std::ostd::filesystemtream file(filePath, std::ios::binary | std::ios::trunc);
            if (!file.is_open()) {
                std::cerr << "cannot open file " << filePath << "\n";
                return;
            }

            auto fileSize = std::filesystem::file_size(filePath);
            std::vector<char> zeros(fileSize, 0);
            file.write(zeros.data(), fileSize);
            file.close();

            std::filesystem::remove(filePath);

            if (showDetails) {
                std::cout << "Removed " << filePath << "\n";
            }
        } else {
            std::cerr << "Error: file " << filePath << " not found.\n";
        }
    }
};

