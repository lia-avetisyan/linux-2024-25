#include <iostream>
#include <future>
#include <chrono>
#include <thread>
#include "ThreadPool/ThreadPool.h"

int dajanik(double value)
{
    std::cout << "Executing value " << value << std::endl;
    return 777;
}
void test1() {

    ThreadPool tp;

    std::future<int> result1 = tp.enqueue(dajanik, 3.14);
    std::future<int> result2 = tp.enqueue(dajanik, 42.0);
    std::future<int> result3 = tp.enqueue(dajanik, 7.89);

    int res1 = result1.get();
    int res2 = result2.get();
    int res3 = result3.get();

    std::cout << "Res1: " << res1 << std::endl;
    std::cout << "Res2: " << res2 << std::endl;
    std::cout << "Res3: " << res3 << std::endl;

}
int add(int x, int y) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return x + y;
}
int main() {
    ThreadPool tp;

    std::future<int> result = tp.enqueue(dajanik, 3.14);

    int value = result.get();

    std::cout << "Result of dajanik: " << value << std::endl;
    test1();

    ThreadPool pool;

    auto future1 = pool.enqueue(add, 3, 5);
    auto future2 = pool.enqueue(add, 20, 24);

    std::cout << "Result 1: " << future1.get() << std::endl;
    std::cout << "Result 2: " << future2.get() << std::endl;

    return 0;
}
