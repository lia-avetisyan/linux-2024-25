#ifndef THREAD_H
#define THREAD_H
#include <iostream>
#include <thread>
#include <mutex>

class LinuxThread
{

public:

    template<typename T, typename... Args>
    explicit LinuxThread(T&& func, Args&&... args)
    {
        threadl = std::thread(std::forward<T>(func), std::forward<Args>(args)...);
    }
    void join()
    {
        if (threadl.joinable())
        {
            threadl.join();
        }
    }

    void detach()
    {
        if (threadl.joinable())
        {
            threadl.detach();
        }
    }

    ~LinuxThread()
    {
        if (threadl.joinable())
        {
            threadl.detach();
        }
    }

private:
    std::thread threadl;
};

class LinuxMutex
{
public:
    void lock() {
        mutexl.lock();
    }

    void unlock() {
        mutexl.unlock();
    }

    bool tryLock() {
        return mutexl.try_lock();
    }

private:
    std::mutex mutexl;
};

class LinuxMutexGuard
{
public:

    explicit LinuxMutexGuard(LinuxMutex& mutex) : mutexl(mutex)
    {
        mutexl.lock();
    }

    ~LinuxMutexGuard()
    {
        mutexl.unlock();
    }

private:
    LinuxMutex& mutexl;
};


#endif //THREAD_H
