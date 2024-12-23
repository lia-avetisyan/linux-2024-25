#include <iostream>
#include <Watcher/DirWatch.h>

int main() {
    try {

        Watcher dir("Test1");

        std::cout << dir.get_path() << std::endl;
        for (const auto& entry : dir) {
            std::cout << entry << std::endl;
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
