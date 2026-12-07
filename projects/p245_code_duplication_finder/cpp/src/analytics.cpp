#include "app.hpp"

#include <iostream>
#include <set>
#include <string>
#include <vector>

using namespace std;

static bool sameTokens(const vector<string> &left, const vector<string> &right) {
    if (left.size() != right.size()) {
        return false;
    }
    for (size_t index = 0; index < left.size(); index += 1) {
        if (left[index] != right[index]) {
            return false;
        }
    }
    return true;
}

void statsLines(Store &store) {
    vector<Block *> blocks = blocksById(store);
    int count = static_cast<int>(blocks.size());
    if (count == 0) {
        cout << "STATS blocks=0 files=0 tokens=0 avg_tokens=0 avg_line=0 "
             << "max_tokens=0 exact_pairs=0 near_pairs=0\n";
        cout << "END 1\n";
        return;
    }
    long long totalTokens = 0;
    long long totalLine = 0;
    int maxTokens = 0;
    set<string> files;
    for (Block *block : blocks) {
        int size = static_cast<int>(block->tokens.size());
        totalTokens += size;
        totalLine += block->line;
        if (size > maxTokens) {
            maxTokens = size;
        }
        files.insert(block->file);
    }
    int exactPairs = 0;
    int nearPairs = 0;
    for (int i = 0; i < count; i += 1) {
        for (int j = i + 1; j < count; j += 1) {
            if (sameTokens(blocks[i]->tokens, blocks[j]->tokens)) {
                exactPairs += 1;
            }
            int lcs = 0;
            int longest = 0;
            int score = similarity(blocks[i]->tokens, blocks[j]->tokens, lcs, longest);
            if (score >= 7000) {
                nearPairs += 1;
            }
        }
    }
    long long avgTokens = totalTokens / count;
    long long avgLine = totalLine / count;
    cout << "STATS blocks=" << count << " files=" << files.size()
         << " tokens=" << totalTokens << " avg_tokens=" << avgTokens
         << " avg_line=" << avgLine << " max_tokens=" << maxTokens
         << " exact_pairs=" << exactPairs << " near_pairs=" << nearPairs << "\n";
    cout << "END 1\n";
}
