#include <iostream>
#include <thread>
#include <chrono>
#include <BlockingQueue/BlockingQueue.h>


void producer(BlockingQueue<int>& queue, int numItems) {
    for (int i = 1; i <= numItems; ++i) {
        std::cout << "Produced: " << i << std::endl;
        queue.push(i);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void consumer(BlockingQueue<int>& queue, int numItems) {
    for (int i = 1; i <= numItems; ++i) {
        int item = queue.pop();
        std::cout << "Consumed: " << item << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
}

int main() {
    constexpr size_t MAX_SIZE = 5;
    constexpr int NUM_ITEMS = 10;

    BlockingQueue<int> queue(MAX_SIZE);

    std::thread producerThread(producer, std::ref(queue), NUM_ITEMS);
    std::thread consumerThread(consumer, std::ref(queue), NUM_ITEMS);

    producerThread.join();
    consumerThread.join();

    return 0;
}
