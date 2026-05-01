#include <iostream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <omp.h>
#include "bloom_filter_parallel.h"

#define main original_main 
#include "bloom_filter_parallel.cpp"
#undef main

using Clock = std::chrono::steady_clock;
using TimePoint = std::chrono::time_point<Clock>;

void print_stats(const std::string& label, int count, std::chrono::nanoseconds duration) {
    double ms = duration.count() / 1e6;
    double ns_per_op = static_cast<double>(duration.count()) / count;

    std::cout << " --- " << label << " ---\n"
              << " Total: " << std::fixed << std::setprecision(3) << ms << " ms\n"
              << " Mean:  " << ns_per_op << " ns/op\n\n";
}

int main() {
    const int n = 1000000; // 1 Million packets
    const double p = 0.01; // acceptable false positive rate
    BloomFilter bf(n, p);
    
    // generate packet workload
    std::vector<header_t> packets(n);
    #pragma omp parallel for
    for(int i = 0; i < n; i++) {
        packets[i] = { (uint16_t)(i % 65535), (uint16_t)((i+1) % 65535), (uint32_t)i, (uint32_t)(i+1), 6 };
    }

    std::cout << "Benchmarking Bloom Filter [m=" << bf.get_size() << ", k=" << bf.get_hash_count() << "]\n\n";

    // insertion benchmark
    TimePoint start = Clock::now();
    #pragma omp parallel for
    for(int i = 0; i < n; i++) {
        bf.add(packets[i]);
    }
    print_stats("INSERTION (Parallel)", n, Clock::now() - start);

    // positive query benchmark
    start = Clock::now();
    for(int i = 0; i < n; i++) {
        if(!bf.check(packets[i])) {
            std::cerr << "Validation failed: False negative detected.\n";
            return 1;
        }
    }
    print_stats("QUERY (True Positives)", n, Clock::now() - start);

    // negative query benchmark
    int false_positives = 0;
    start = Clock::now();
    for(int i = 0; i < n; i++) {
        header_t ghost = {0, 0, (uint32_t)(i + n + 1), 0, 17};
        if(bf.check(ghost)) {
            false_positives++;
        }
    }


    print_stats("QUERY (Negative)", n, Clock::now() - start);

    double fp_rate = (static_cast<double>(false_positives) / n) * 100.0;
    std::cout << "False Positive Count: " << false_positives << " (" << fp_rate << "%)\n";

    return 0;
}