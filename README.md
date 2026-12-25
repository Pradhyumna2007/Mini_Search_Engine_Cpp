# DocSeek - Mini Search Engine in C++

A command-line search engine built from scratch in C++17 using only the standard library. It indexes text documents with a sparse inverted index and ranks results using BM25.

## Features

- Loads every `.txt` file in the `data` folder
- Lowercasing, punctuation removal and rule-based stemming
- Single-word and multi-word AND queries
- BM25 relevance ranking
- Sparse in-memory inverted index
- Unit tests and a benchmark

## Project Structure

```text
├── src/
│   ├── main.cpp                  # Program flow and query loop
│   ├── tokenizer.h / .cpp        # Text cleaning and stemming
│   ├── indexer.h / .cpp          # File loading and index construction
│   └── ranker.h / .cpp           # AND matching, BM25 and sorting
├── tests/test_main.cpp           # 10 unit tests
├── Benchmark/benchmark.cpp       # Speed and memory benchmark
└── data/                         # Documents to search
```

## How to Run

```bash
g++ -std=c++17 -O2 src/*.cpp -o search
./search
```

Type a query, or `exit` to quit.

## Tests

```bash
g++ -std=c++17 tests/test_main.cpp src/tokenizer.cpp src/indexer.cpp src/ranker.cpp -o run_tests
./run_tests
```

## Benchmark

```bash
g++ -std=c++17 -O2 Benchmark/benchmark.cpp src/tokenizer.cpp src/indexer.cpp src/ranker.cpp -o bench
./bench
```

Results on 5,000 generated documents (1.5 million words, 10,000 unique words), measured on a 2-core Linux machine. Timings vary between machines.

| Measure | Dense counts | Sparse index |
|---|---|---|
| Memory for index entries | 190 MB | 10.5 MB |
| Indexing time, including file reading | about 310 ms | about 240 ms |
| Average two-word search | about 0.29 ms | about 0.26 ms |

Memory figures exclude hash map overhead.

## How It Works

### Inverted index

```cpp
unordered_map<string, vector<pair<int, int>>>
```

Each word maps to (document ID, count) pairs, only for documents that contain it.

### Ranking

A document must contain every query word. Its score is the sum of the BM25 score of each word:

```text
IDF   = ln((N - df + 0.5) / (df + 0.5) + 1)
score = IDF × f × (k1 + 1) / (f + k1 × (1 - b + b × len / avgLen))
```

- `f`: occurrences of the word in the document
- `df`: number of documents containing the word
- `N`: total number of documents
- `len`, `avgLen`: document length and average document length
- `k1 = 1.2`, `b = 0.75`

## Limitations

- The stemmer is basic. For example, "making" becomes "mak" and does not match "make".
- Words in a query can appear anywhere in a document; phrase search is not supported.
- Only English letters and digits are reliably handled.
- The index is rebuilt each time the program starts.

## Future Improvements

- Phrase search using word positions
- Saving the index to disk
- Returning only the top results using a heap

## Author

**Pradhyumna Gopisetti** - [GitHub](https://github.com/Pradhyumna2007)

## License

This project is open-source and available under the MIT License.
