#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <vector>
#include <queue>
#include <thread>
#include <atomic>
#include <functional>
#include <future>
#include <mutex>
#include <condition_variable>
#include <type_traits>

template <typename T>
class BlockingQueue {
public:
    std::queue<T> buffer;
    const size_t MAX;
    std::mutex mtx;
    std::condition_variable c_producer;
    std::condition_variable c_consumer;

    BlockingQueue(size_t mSize) : MAX(mSize) {}
    ~BlockingQueue() {}

    void push(const T& item)
    {
        std::unique_lock<std::mutex> lock(mtx);
        c_producer.wait(lock, [this] { return buffer.size() < MAX; });
        buffer.push(item);
        c_consumer.notify_one();
    }

    void push(T&& item)
    {
        std::unique_lock<std::mutex> lock(mtx);
        c_producer.wait(lock, [this] { return buffer.size() < MAX; });
        buffer.push(std::move(item));
        c_consumer.notify_one();
    }

    T pop()
    {
        std::unique_lock<std::mutex> lock(mtx);

        c_consumer.wait(lock, [this]
        {
            return !buffer.empty();
        });

        T item = buffer.front();
        buffer.pop();
        c_producer.notify_one();

        return item;
    }

    bool try_push(const T& item)
    {
        std::unique_lock<std::mutex> lock(mtx);

        if (buffer.size() < MAX)
        {
            buffer.push(item);
            c_consumer.notify_one();
            return true;
        }
        return false;
    }

    bool try_pop(T& item)
    {
        std::unique_lock<std::mutex> lock(mtx);
        if (!buffer.empty())
        {
            item = buffer.front();
            buffer.pop();
            c_producer.notify_one();
            return true;
        }
        return false;
    }

};
class ThreadPool
{
public:
    ThreadPool(size_t count = std::thread::hardware_concurrency())
    : stop(false), TaskBuffer(100)
    {
        size_t TCount;
        if (count == 0)
        {
            TCount = std::thread::hardware_concurrency();
        }
        else
        {
            TCount = count;
        }


        for (size_t i = 0; i < TCount; ++i)
        {
            workers.emplace_back(&ThreadPool::worker, this);
        }
    }

    ~ThreadPool()
    {
        stop = true;

        for (size_t i = 0; i < workers.size(); ++i)
        {
            TaskBuffer.push(nullptr);
        }

        for (std::vector<std::thread>::iterator worker = workers.begin(); worker != workers.end(); ++worker)
        {
            if (worker->joinable())
            {
                worker->join();
            }
        }
    }

    template <typename F, typename... Args>
    auto enqueue(F&& f, Args&&... args) -> std::future<typename std::result_of<F(Args...)>::type>
    {
        using ReturnType = typename std::result_of<F(Args...)>::type;

        auto task = std::make_shared<std::packaged_task<ReturnType()>>
        (
            std::bind(std::forward<F>(f), std::forward<Args>(args)...)
        );

        std::future<ReturnType> res = task->get_future();
        TaskBuffer.push([task]() { (*task)(); });
        condition.notify_one();
        return res;
    }

private:

    void worker()
    {
        while (!stop)
        {
            std::function<void()> task = TaskBuffer.pop();
            if (task)
            {
                task();
            }
        }
    }

    BlockingQueue<std::function<void()>> TaskBuffer;
    std::vector<std::thread> workers;
    std::condition_variable condition;
    std::atomic<bool> stop;

};

#endif // THREAD_POOL_H
