#include <iostream>
#include <future>
#include <vector>
#include <chrono>
#include <random>

void print_fibonacci(const std::string& name, int n, bool delay) {
    if (n <= 0) return;
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        if (delay)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        std::cout << name << " " << a << std::endl;
        long long next = a + b;
        a = b;
        b = next;
    }
}

void print_natural(const std::string& name, int n, bool delay) {
    for (int i = 1; i <= n; ++i) {
        if (delay)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        std::cout << name << " " << i << std::endl;
    }
}

void print_random(const std::string& name, int n, bool delay) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(1, 1000);
    for (int i = 0; i < n; ++i) {
        if (delay)
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        std::cout << name << " " << dist(rng) << std::endl;
    }
}

int main() {
    const int n1 = 25, n2 = 25, n3 = 25;
    const bool use_delay = false;

    auto f1 = std::async(std::launch::async, print_fibonacci, "thread1", n1, use_delay);
    auto f2 = std::async(std::launch::async, print_natural,   "thread2", n2, use_delay);
    auto f3 = std::async(std::launch::async, print_random,    "thread3", n3, use_delay);

    f1.get();
    f2.get();
    f3.get();

    std::cout << "All threads finished." << std::endl;
    return 0;
}