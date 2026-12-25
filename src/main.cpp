#include "indexer.h"
#include "ranker.h"
#include "tokenizer.h"
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <iostream>
#include <numeric>
using namespace std;
namespace fs = std::filesystem;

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
