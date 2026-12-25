#pragma once
#include <string>
#include <unordered_map>
#include <vector>

// word -> frequency of that word in each document
using Index = std::unordered_map<std::string, std::vector<int>>;

// Load every .txt file in the data folder
std::vector<std::string> findFiles();

// Build the index and record the number of words in each document
void parseFiles(const std::vector<std::string> &files, Index &index, std::vector<int> &docLength);
