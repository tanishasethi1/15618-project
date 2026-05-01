// Sequential baseline of Bloom Filter Implementation

#include "bloom_filter_seq.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <bitset>
#include <string>
#include <sstream>
#include <functional>
#include <cstring>

// algorithm tests whether an element is a member of a set
// Packet Data: source port, destination port, source IP, destination IP, protocol, etc. of packets

class BloomFilter {
    private:
        int m; // size of bit array
        int k; // number of hashes
        int n; // number of packets we want to filter
        double p; // false positive rate we are ok with
        std::vector<bool> bit_array; // bit array to store the bloom filter

    public:
        BloomFilter(int expected_items, double false_pos_rate) {
            n = expected_items;
            p = false_pos_rate;
            m = get_size();
            k = get_hash_count();
            bit_array.resize(m, false); // initialize bit array with false
        }
        
    void add(const header_t &packet) {
        // add an item in the bloom filter
        size_t h1 = std::hash<int>{}(packet.src_ip ^ packet.dest_port ^ packet.protocol); 
        size_t h2 = std::hash<int>{}(packet.dest_ip ^ packet.src_port);

        for (int i = 0; i < k; i++) {
            size_t idx = (h1 + (size_t)i * h2) % m;
            bit_array[idx] = true;
        }
        return;
    }

    bool check(const header_t &packet) {
        // check if an item is in the bloom filter
        size_t h1 = std::hash<int>{}(packet.src_ip ^ packet.dest_port ^ packet.protocol); 
        size_t h2 = std::hash<int>{}(packet.dest_ip ^ packet.src_port);

        for (int i = 0; i < k; i++) {
            size_t tmp = (size_t)i * h2;
            size_t idx = (h1 + tmp) % m;
            if (!bit_array[idx]) {
                return false;
            }
        }
        return true;
    }

    int get_size() {
        // return size of bit array
        m = -(n * log(p)) / (pow(log(2), 2));
        return m;
    }

    
    int get_hash_count() {
        // return number of hash functions
        k = (m/n) * log(2);
        return k;
    }

};
