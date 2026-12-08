#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

void vector_sum_part(const std::vector<double>& a, std::vector<double>& b, size_t start, size_t end) {
    for (size_t i{ start }; i < end; ++i) {
        b[i] = a[i] + a[i];
    }
}

double run_parallel_sum(const std::vector<double>& a, std::vector<double>& b, size_t size, int num_threads) {
    std::vector<std::thread> threads;
    size_t chunk_size{ size / num_threads };
    auto start_time{ std::chrono::steady_clock::now() };

    for (int i{}; i < num_threads; ++i) {
        size_t start{ i * chunk_size };
        size_t end{ (i == num_threads - 1) ? size : start + chunk_size };
        threads.emplace_back(vector_sum_part, std::cref(a), std::ref(b), start, end);
    }
    for (auto& th : threads) {
        th.join();
    }
    auto end_time{ std::chrono::steady_clock::now() };
    std::chrono::duration<double> diff{ end_time - start_time };
    return diff.count();
}

int main() {
    setlocale(LC_ALL, "RU");

    unsigned int cores{ std::thread::hardware_concurrency() };
    std::cout << "Количество аппаратных ядер - " << cores << std::endl << std::endl;

    std::vector<size_t> sizes{ 1'000, 10'000, 100'000, 1'000'000 };
    std::vector<int> thread_counts{ 1, 2, 4, 8, 16 };

    size_t max_size{ sizes.back() };
    std::vector<double> A(max_size, 1);
    std::vector<double> B(max_size, 0);

    for (size_t size : sizes) {
        std::cout << std::setw(18) << size;
    }
    std::cout << std::endl;

    for (int threads : thread_counts) {
        std::cout << std::to_string(threads) + " потоков\t";
        for (size_t size : sizes) {
            double time_taken{ run_parallel_sum(A, B, size, threads) };
            std::cout << std::fixed << std::setprecision(7) << time_taken << "s" << std::setw(6) << " ";
        }
        std::cout << std::endl;
    }
    return EXIT_SUCCESS;
}