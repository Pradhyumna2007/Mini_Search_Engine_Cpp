#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include "../src/indexer.h"
#include "../src/ranker.h"
using namespace std;
using Clock = chrono::steady_clock;
namespace fs = std::filesystem;

// Turns a number into a made-up word, such as "qbaa"
string makeWord(int id) {
    string w = "q";
    for (int i = 0; i < 3; i++) {
        w += static_cast<char>('a' + id % 26);
        id /= 26;
    }
    return w + "o";
}

int main() {
    const int DOCS = 5000, WORDS_PER_DOC = 300, VOCAB = 10000, RUNS = 1000;
    const fs::path dir = "bench_data";
    fs::create_directories(dir);

    // Some words are common and most are rare, as in real text
    mt19937 rng(42);
    vector<double> weights(VOCAB);
    for (int i = 0; i < VOCAB; i++) weights[i] = 1.0 / (i + 1);
    discrete_distribution<int> pick(weights.begin(), weights.end());

    vector<string> files;
    for (int d = 0; d < DOCS; d++) {
        files.push_back((dir / ("d" + to_string(d) + ".txt")).string());
        ofstream out(files.back());
        for (int i = 0; i < WORDS_PER_DOC; i++) out << makeWord(pick(rng)) << ' ';
    }

    Index index;
    vector<int> length;
    auto start = Clock::now();
    parseFiles(files, index, length);
    double indexMs = chrono::duration<double, milli>(Clock::now() - start).count();

    // Two-word queries mixing common and less common words
    vector<vector<string>> queries = {
        {makeWord(0), makeWord(1)},
        {makeWord(5), makeWord(50)},
        {makeWord(100), makeWord(500)},
    };
    size_t matches = 0;
    start = Clock::now();
    for (int i = 0; i < RUNS; i++) matches += search(queries[i % queries.size()], index, length).size();
    double searchUs = chrono::duration<double, micro>(Clock::now() - start).count() / RUNS;

    cout << "Documents: " << DOCS << "\n";
    cout << "Total words: " << DOCS * WORDS_PER_DOC << "\n";
    cout << "Unique words: " << index.size() << "\n";
    cout << "Indexing time: " << indexMs << " ms\n";
    cout << "Average search time: " << searchUs << " microseconds\n";
    cout << "Average matches: " << matches / RUNS << "\n";
    size_t bytes = 0;
    for (const auto &entry : index) bytes += entry.second.capacity() * sizeof(pair<int, int>);
    cout << "Index counts memory: " << bytes / (1024.0 * 1024.0) << " MB\n";

    fs::remove_all(dir);
}
