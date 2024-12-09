#include <iostream>
#include <fstream>
#include <sys/mman.h>
#include <sys/types.h>
#include <fcntl.h>
#include <unistd.h>
#include <cstring>
#include <type_traits>

#ifndef SERDES_H
#define SERDES_H


template <typename T>
void serialize(const T& object, const std::string& filename) {
    static_assert(std::is_trivially_copyable<T>::value, "Must be trivially copyable type");
    int fd = open(filename.c_str(), O_RDWR | O_CREAT | O_TRUNC, 0666);
    if (fd == -1) {
        perror("Failed to open the file");
        return;
    }
    if (ftruncate(fd, sizeof(T)) == -1) {
        perror("Failed to resize the file");
        close(fd);
        return;
    }
    void* map = mmap(nullptr, sizeof(T), PROT_WRITE, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        perror("Failed to mmap file");
        close(fd);
        return;
    }
    std::memcpy(map, &object, sizeof(T));

    munmap(map, sizeof(T));
    close(fd);
}

template <typename T>
void deserialize(T& object, const std::string& filename) {
    static_assert(std::is_trivially_copyable<T>::value, "Must be trivially copyable type");
    int fd = open(filename.c_str(), O_RDONLY);
    if (fd == -1) {
        perror("Failed to open file");
        return;
    }

    void* map = mmap(nullptr, sizeof(T), PROT_READ, MAP_SHARED, fd, 0);
    if (map == MAP_FAILED) {
        perror("Failed to mmap file");
        close(fd);
        return;
    }

    std::memcpy(&object, map, sizeof(T));

    munmap(map, sizeof(T));
    close(fd);
}

#endif
