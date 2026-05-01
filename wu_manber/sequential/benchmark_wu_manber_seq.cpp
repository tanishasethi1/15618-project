#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include "wu_manber.h"

using Clock = std::chrono::steady_clock;
using TimePoint = std::chrono::time_point<Clock>;

void print_stats(const std::string& label, int count, std::chrono::nanoseconds duration) {
    double ms = duration.count() / 1e6;
    double ns_per_op = static_cast<double>(duration.count()) / count;

    std::cout << " --- " << label << " ---\n"
              << " Total: " << std::fixed << std::setprecision(3) << ms << " ms\n"
              << " Mean:  " << ns_per_op << " ns/op\n\n";
}

int main(int argc, char* argv[]) {
    int n = 1000000;      // 1 Mil packets 
    int num_rules = 1000;

    if (argc >= 2) n = std::atoi(argv[1]);
    if (argc >= 3) num_rules = std::atoi(argv[2]);

    // rule generation: format "AAA.BBB.CCC.DDD:PPPPP"
    std::vector<std::string> rules;
    for (int i = 0; i < num_rules; i++) {
        char buf[32];
        snprintf(buf, sizeof(buf), "%03d.%03d.%03d.%03d:%05d",
                (i*7)%256, (i*13)%256, (i*17)%256, (i*19)%256, (i*1000)%100000);
        rules.push_back(std::string(buf)); 
    }

    // pkt workload: add rule[0] to the middle of noise
    std::string match_rule = rules[0];
    std::vector<std::string> packets(n);
    for (int i = 0; i < n; i++) {
        std::string p(64, 'x');
        int mid = (64 - (int)match_rule.size()) / 2;
        for (int j = 0; j < (int)match_rule.size(); j++)
            p[mid + j] = match_rule[j];
        packets[i] = p;
    }

    std::cout << "Benchmarking Wu-Manber [rules=" << rules.size() << ", pattern_len=" << match_rule.size() << "]\n\n";

    // preprocess
    TimePoint start = Clock::now();
    preprocess(rules);
    print_stats("PREPROCESSING (Tables Build)", rules.size(), Clock::now() - start);

    // positive queries
    start = Clock::now();
    for (int i = 0; i < n; i++) {
        if (!WuManber(rules, packets[i])) {
            std::cerr << "Validation failed: False negative detected.\n";
            return 1; 
        }
    }
    print_stats("QUERY (True Positives)", n, Clock::now() - start);

    // negative queries
    std::vector<std::string> ghost_packets(n, std::string(64, 'y'));
    int false_positives = 0;
    
    start = Clock::now();
    for (int i = 0; i < n; i++) {
        if (WuManber(rules, ghost_packets[i])) {
            false_positives++;
        }
    }
    print_stats("QUERY (Potential Negatives)", n, Clock::now() - start);

    double fp_rate = (static_cast<double>(false_positives) / n) * 100.0;
    std::cout << "False Positive Count: " << false_positives << " (" << fp_rate << "%)\n";

    return 0;
}