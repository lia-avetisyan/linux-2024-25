#pragma once
#include <dirent.h>
#include <stack>
#include <string>

class Directory {
public:
    explicit Directory(const std::string& path) : dirPath(path) {}

    class RecursiveDirectoryIterator {
    public:
        RecursiveDirectoryIterator(const std::string& rootPath);
        ~RecursiveDirectoryIterator();

        RecursiveDirectoryIterator& operator++();
        const std::string& operator*() const;

        bool operator!=(const RecursiveDirectoryIterator& other) const;

    private:
        std::stack<DIR*> dirStack;
        std::stack<std::string> pathStack;
        dirent* currentEntry;
        std::string currentPath;

        void openDir(const std::string& path);
    };

    RecursiveDirectoryIterator begin() const;
    RecursiveDirectoryIterator end() const;

private:
    std::string dirPath;
};

