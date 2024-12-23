#include <iostream>
#include <thread>
#include <mutex>
#include <thread.h>
int main() {
    LinuxMutex mutex;
    int counter = 0;

    auto increment = [&]() {
        for (int i = 0; i < 1000; ++i) {
            LinuxMutexGuard lock(mutex);
            ++counter;
        }
    };

    LinuxThread thread1(increment);
    std::cout << "Value: " << counter << std::endl;
    LinuxThread thread2(increment);
    std::cout << "Value: " << counter << std::endl;

    thread1.join();
    std::cout << "Value: " << counter << std::endl;
    thread2.join();

    std::cout << "Value: " << counter << std::endl;
    return 0;
}