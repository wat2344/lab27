#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <random>
#include <chrono>
#include <vector>

std::mutex cout_mutex;
std::mutex cv_mutex;
std::condition_variable cv;
int finished_count = 0;

void print_fibonacci(const std::string& name, int n, bool delay) {
    if (n <= 0) {

        std::lock_guard<std::mutex> lk(cv_mutex);
        ++finished_count;
        cv.notify_one();
        return;
    }
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        if (delay)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));

        {
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << name << " " << a << std::endl;
        }
        long long next = a + b;
        a = b;
        b = next;
    }
    {
        std::lock_guard<std::mutex> lk(cv_mutex);
        ++finished_count;
        cv.notify_one();
    }
}

void print_natural(const std::string& name, int n, bool delay) {
    for (int i = 1; i <= n; ++i) {
        if (delay)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        {
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << name << " " << i << std::endl;
        }
    }
    {
        std::lock_guard<std::mutex> lk(cv_mutex);
        ++finished_count;
        cv.notify_one();
    }
}

void print_random(const std::string& name, int n, bool delay) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 1000);
    for (int i = 0; i < n; ++i) {
        if (delay)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        {
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << name << " " << dist(rng) << std::endl;
        }
    }
    {
        std::lock_guard<std::mutex> lk(cv_mutex);
        ++finished_count;
        cv.notify_one();
    }
}

int main() {
    const int n1 = 25, n2 = 25, n3 = 25;
    const bool use_delay = false;

    std::thread t1(print_fibonacci, "thread1", n1, use_delay);
    std::thread t2(print_natural,   "thread2", n2, use_delay);
    std::thread t3(print_random,    "thread3", n3, use_delay);


    {
        std::unique_lock<std::mutex> lk(cv_mutex);
        cv.wait(lk, []{ return finished_count == 3; });
    }

    std::cout << "All threads finished. Main thread notified." << std::endl;
    t1.join();
    t2.join();
    t3.join();

    return 0;
}