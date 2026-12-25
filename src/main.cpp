#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;
namespace fs = std::filesystem;

// word -> frequency of that word in each document
using Index = unordered_map<string, vector<int>>;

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

// Load every .txt file in the data folder
vector<string> findFiles() {
    vector<string> files;
    for (const string dir : {"data", "../data"}) {
        if (!fs::is_directory(dir)) continue;
        for (const auto &entry : fs::directory_iterator(dir)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                files.push_back(entry.path().string());
            }
        }
        break;
    }
    sort(files.begin(), files.end());
    return files;
}

void parseFiles(const vector<string> &files, Index &index, vector<int> &docLength) {
    int N = files.size();
    docLength.assign(N, 0);
    for (int d = 0; d < N; d++) {
        ifstream in(files[d]);
        if (!in.is_open()) {
            cout << "Error opening: " << files[d] << "\n";
            continue;
        }
        string line;
        while (getline(in, line)) {
            for (const string &w : tokenize(line)) {
                auto it = index.try_emplace(w, N, 0).first;
                it->second[d]++;
                docLength[d]++;
            }
        }
    }
}

// f = count in document, df = documents containing the word
double bm25(int f, int df, int len, double avgLen, int N) {
    const double k1 = 1.2, b = 0.75;
    double idf = log((N - df + 0.5) / (df + 0.5) + 1.0);
    return idf * f * (k1 + 1) / (f + k1 * (1 - b + b * len / avgLen));
}

// AND query: a document must contain every query word.
// Returns (score, document id), best first.
vector<pair<double, int>> search(const vector<string> &words, const Index &index,
                                 const vector<int> &docLength) {
    int N = docLength.size();
    double avgLen = accumulate(docLength.begin(), docLength.end(), 0.0) / N;
    vector<double> score(N, 0.0);
    vector<int> matched(N, 0);

    for (const string &w : words) {
        auto it = index.find(w);
        if (it == index.end()) return {};
        const vector<int> &freq = it->second;
        int df = count_if(freq.begin(), freq.end(), [](int x) { return x > 0; });
        for (int d = 0; d < N; d++) {
            if (freq[d] == 0) continue;
            score[d] += bm25(freq[d], df, docLength[d], avgLen, N);
            matched[d]++;
        }
    }

    vector<pair<double, int>> ranking;
    for (int d = 0; d < N; d++) {
        if (matched[d] == static_cast<int>(words.size())) {
            ranking.push_back({score[d], d});
        }
    }
    sort(ranking.begin(), ranking.end(), [](const auto &a, const auto &b) {
        return a.first != b.first ? a.first > b.first : a.second < b.second;
    });
    return ranking;
}

int main() {
    vector<string> files = findFiles();
    if (files.empty()) {
        cout << "No .txt files found in the data folder.\n";
        return 1;
    }

    Index index;
    vector<int> docLength;
    parseFiles(files, index, docLength);

    cout << "Documents indexed: " << files.size() << "\n";
    cout << "Unique tokens: " << index.size() << "\n";
    cout << "Total words indexed: " << accumulate(docLength.begin(), docLength.end(), 0) << "\n";

    long long totalTime = 0;
    int queryCount = 0;
    string query;

    while (true) {
        cout << "\nEnter your search query (or 'exit'): ";
        if (!getline(cin, query) || query == "exit") break;

        vector<string> words = tokenize(query);
        if (words.empty()) {
            cout << "No valid words entered.\n";
            continue;
        }
        // count a repeated query word only once
        sort(words.begin(), words.end());
        words.erase(unique(words.begin(), words.end()), words.end());

        auto start = chrono::steady_clock::now();
        auto results = search(words, index, docLength);
        auto end = chrono::steady_clock::now();
        auto time = chrono::duration_cast<chrono::microseconds>(end - start).count();

        if (results.empty()) {
            cout << "No document contains all query words.\n";
        } else {
            cout << "\n* BM25 Ranked Results\n";
            int rank = 1;
            for (const auto &[s, d] : results) {
                cout << rank++ << ". " << fs::path(files[d]).filename().string()
                     << " --> Score = " << s << "\n";
            }
        }
        cout << "Search time: " << time << " microseconds\n";
        totalTime += time;
        queryCount++;
    }

    if (queryCount > 0) {
        cout << "\nAverage search time: " << static_cast<double>(totalTime) / queryCount
             << " microseconds\n";
    }
    return 0;
}
