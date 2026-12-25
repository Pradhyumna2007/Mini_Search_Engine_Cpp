#include "ranker.h"
#include <algorithm>
#include <cmath>
#include <numeric>
using namespace std;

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
