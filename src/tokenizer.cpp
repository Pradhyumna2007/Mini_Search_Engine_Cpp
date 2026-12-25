#include "tokenizer.h"
#include <cctype>
#include <sstream>
using namespace std;

// Simple rule-based stemming: "searching" -> "search", "libraries" -> "library"
string stem(string w) {
    auto endsWith = [&](const string &s) {
        return w.size() >= s.size() && w.compare(w.size() - s.size(), s.size(), s) == 0;
    };
    size_t n = w.size();

    if (n > 4 && endsWith("ies")) {
        w.replace(n - 3, 3, "y");
    } else if ((n > 5 && endsWith("ing")) || (n > 4 && endsWith("ed"))) {
        w.erase(n - (endsWith("ing") ? 3 : 2));
        // "runn" -> "run"
        size_t m = w.size();
        if (m > 2 && w[m - 1] == w[m - 2] && string("bdgmnprt").find(w[m - 1]) != string::npos) {
            w.pop_back();
        }
    } else if (n > 3 && endsWith("s") && !endsWith("ss") && !endsWith("us") && !endsWith("is")) {
        w.pop_back();
    }
    return w;
}

// Lowercase, remove punctuation, split into words and stem them
vector<string> tokenize(const string &text) {
    string cleaned;
    for (unsigned char c : text) {
        cleaned.push_back(isalnum(c) ? static_cast<char>(tolower(c)) : ' ');
    }
    stringstream ss(cleaned);
    vector<string> words;
    string w;
    while (ss >> w) {
        words.push_back(stem(w));
    }
    return words;
}
