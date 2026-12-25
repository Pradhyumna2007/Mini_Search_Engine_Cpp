#include "indexer.h"
#include "tokenizer.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
using namespace std;
namespace fs = std::filesystem;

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
                Postings &postings = index[w];
                // documents are read in order, so only the last entry can be this one
                if (postings.empty() || postings.back().first != d) {
                    postings.push_back({d, 0});
                }
                postings.back().second++;
                docLength[d]++;
            }
        }
    }
}
