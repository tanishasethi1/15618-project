#ifndef WU_MANBER_H
#define WU_MANBER_H

#include <string>
#include <vector>
using namespace std;

int HashPattern(std::string& five_tuple, int tuple_index, int subpattern_length);

int HashB(const std::string& five_tuple, int tuple_index);

bool WuManber(std::vector<std::string>& five_tuples, std::string& text);

void preprocess(vector<string>& five_tuples);

#endif