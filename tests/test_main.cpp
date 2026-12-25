#include <iostream>
#include <string>
#include <vector>
#include "../src/indexer.h"
#include "../src/ranker.h"
#include "../src/tokenizer.h"
using namespace std;

int failures = 0;

void check(bool condition, const string &name) {
    cout << (condition ? "PASS  " : "FAIL  ") << name << "\n";
    if (!condition) failures++;
}

using Words = vector<string>;

int main() {
    // Tokenizer
    check(tokenize("Hello, WORLD!") == Words{"hello", "world"}, "lowercases and removes punctuation");
    check(tokenize("!!! ...").empty(), "punctuation only gives no words");
    check(tokenize("libraries searching running") == Words{"library", "search", "run"}, "stems common endings");
    check(tokenize("class status analysis") == Words{"class", "status", "analysis"}, "keeps words ending in ss, us, is");

    // Small index: doc 0, doc 1, doc 2
    Index index = {
        {"apple", {{0, 3}, {1, 1}}},
        {"mango", {{0, 1}, {2, 1}}},
        {"kiwi",  {{2, 1}}},
    };
    vector<int> length = {10, 10, 10};

    auto apple = search({"apple"}, index, length);
    check(apple.size() == 2, "finds only documents containing the word");
    check(apple.size() == 2 && apple[0].second == 0, "higher frequency ranks first");

    auto both = search({"apple", "mango"}, index, length);
    check(both.size() == 1 && both[0].second == 0, "AND query needs every word");

    check(search({"banana"}, index, length).empty(), "unknown word gives no results");
    check(search({"apple", "kiwi"}, index, length).empty(), "no shared document gives no results");

    // Same count in a shorter document should score higher
    auto shorter = search({"apple"}, Index{{"apple", {{0, 1}, {1, 1}}}}, vector<int>{100, 5});
    check(shorter.size() == 2 && shorter[0].second == 1, "shorter document ranks first");

    cout << "\n" << (failures == 0 ? "All tests passed." : to_string(failures) + " test(s) failed.") << "\n";
    return failures == 0 ? 0 : 1;
}
