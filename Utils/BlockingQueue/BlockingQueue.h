#ifndef BLOCKING_QUEUE_H
#define BLOCKING_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>

template <typename T>
class BlockingQueue {
public:
    std::queue<T> buffer;
    const size_t MAX;
    std::mutex mtx;
    std::condition_variable c_producer;
    std::condition_variable c_consumer;

    BlockingQueue(size_t mSize) : MAX(mSize) {}

    void push(const T& item)
    {
        std::unique_lock<std::mutex> lock(mtx);
        c_producer.wait(lock, [this] { return buffer.size() < MAX; });
        buffer.push(item);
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
};

#endif // BLOCKING_QUEUE_H
