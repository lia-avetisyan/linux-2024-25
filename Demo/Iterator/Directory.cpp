#include <iostream>
#include <cstring>
#include "Iterator/Directory.h"

Directory::RecursiveDirectoryIterator::RecursiveDirectoryIterator(const std::string& rootPath) {
    openDir(rootPath);
}

Directory::RecursiveDirectoryIterator::~RecursiveDirectoryIterator() {
    while (!dirStack.empty()) {
        closedir(dirStack.top());
        dirStack.pop();
    }
}

void Directory::RecursiveDirectoryIterator::openDir(const std::string& path) {
    DIR* dir = opendir(path.c_str());
    if (dir) {
        dirStack.push(dir);
        pathStack.push(path);
        currentEntry = readdir(dir);
        currentPath = path;
    } else {
        currentEntry = nullptr;
    }
}

Directory::RecursiveDirectoryIterator& Directory::RecursiveDirectoryIterator::operator++() {
    if (currentEntry) {
        currentEntry = readdir(dirStack.top());
        while (!currentEntry && !dirStack.empty()) {
            closedir(dirStack.top());
            dirStack.pop();
            pathStack.pop();
            if (!dirStack.empty()) {
                currentEntry = readdir(dirStack.top());
            }
        }
        if (currentEntry && currentEntry->d_type == DT_DIR &&
            std::strcmp(currentEntry->d_name, ".") != 0 &&
            std::strcmp(currentEntry->d_name, "..") != 0) {
            std::string newPath = currentPath + "/" + currentEntry->d_name;
            openDir(newPath);
            }
    }
    return *this;
}

const std::string& Directory::RecursiveDirectoryIterator::operator*() const {
    return currentPath;
}

bool Directory::RecursiveDirectoryIterator::operator!=(const RecursiveDirectoryIterator& other) const {
    return !dirStack.empty();
}

Directory::RecursiveDirectoryIterator Directory::begin() const {
    return RecursiveDirectoryIterator(dirPath);
}

Directory::RecursiveDirectoryIterator Directory::end() const {
    return RecursiveDirectoryIterator("");
}

int main(int argc, char** argv) {
    std::cout<<"OKAY\n";
}
