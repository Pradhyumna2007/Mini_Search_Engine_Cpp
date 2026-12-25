#pragma once
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// word -> (document id, count) pairs, only for documents that contain the word
using Postings = std::vector<std::pair<int, int>>;
using Index = std::unordered_map<std::string, Postings>;

// Load every .txt file in the data folder
std::vector<std::string> findFiles();

// Build the index and record the number of words in each document
void parseFiles(const std::vector<std::string> &files, Index &index, std::vector<int> &docLength);
