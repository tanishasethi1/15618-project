// Parallel version of Bloom Filter Implementation

#include "bloom_filter_parallel.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <omp.h>

class BloomFilter {
private:
    int m_size;      // total bits
    int k;           // num hash functions
    int expected_n;
    double target_p;
    std::vector<char> bitarray;

public:
    BloomFilter(int n, double p) : expected_n(n), target_p(p) 
    {
        m_size = static_cast<int>(-(n * log(p)) / (pow(log(2), 2)));
        k = static_cast<int>((m_size / (double)n) * log(2)); // num_hashes
        
        if (k < 1) k = 1;
        
        bitarray.resize(m_size, 0); 
    }
    
    void add(const header_t &pkt) {
        // double hashing
        size_t h1 = std::hash<int>{}(pkt.src_ip ^ pkt.dest_port ^ pkt.protocol); 
        size_t h2 = std::hash<int>{}(pkt.dest_ip ^ pkt.src_port);

        // pragma for measurements
        #pragma omp parallel for
        for (int i = 0; i < k; i++) {

            size_t tmp = (size_t)i * h2;
            size_t idx = (h1 + tmp) % m_size;
            bitarray[idx] = 1;
        }
    }

    bool check(const header_t &pkt) {
        size_t h1 = std::hash<int>{}(pkt.src_ip ^ pkt.dest_port ^ pkt.protocol); 
        size_t h2 = std::hash<int>{}(pkt.dest_ip ^ pkt.src_port);

        bool found = true;
        
        for (int i = 0; i < k; i++) {
            size_t idx = (h1 + (size_t)i * h2) % m_size;
            if (bitarray[idx] == 0) {
                found = false;
                break; // stop early if we find a 0
            }
        }
        return found;
    }

    int get_size() {
        // return size of bit array
        return m_size;
    }

    int get_hash_count() {
        // return number of hash functions
        return k;
    }
};