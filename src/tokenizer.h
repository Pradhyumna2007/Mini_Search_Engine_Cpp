#pragma once
#include <string>
#include <vector>

// Lowercase, remove punctuation, split into words and stem them
std::vector<std::string> tokenize(const std::string &text);
