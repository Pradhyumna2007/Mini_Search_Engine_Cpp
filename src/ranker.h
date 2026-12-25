#pragma once
#include "indexer.h"
#include <utility>

// AND query: returns (score, document id) pairs, best first
std::vector<std::pair<double, int>> search(const std::vector<std::string> &words, const Index &index,
                                           const std::vector<int> &docLength);
