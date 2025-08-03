#include <chrono>
#include <memory>
#include <vector>
#include "my_shared_ptr.hpp"

void benchmark_std_shared_ptr() {
    const int N = 1000000;
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<std::shared_ptr<int>> vec;
    for (int i = 0; i < N; ++i) {
        vec.push_back(std::make_shared<int>(i));
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "std::shared_ptr: "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
              << " ms\n";
}

void benchmark_my_shared_ptr() {
    const int N = 1000000;
    auto start = std::chrono::high_resolution_clock::now();
    std::vector<MySharedPtr<int>> vec;
    for (int i = 0; i < N; ++i) {
        vec.emplace_back(new int(i));
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::cout << "MySharedPtr:     "
              << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count()
              << " ms\n";
}

int main() {
    benchmark_std_shared_ptr();
    benchmark_my_shared_ptr();
}