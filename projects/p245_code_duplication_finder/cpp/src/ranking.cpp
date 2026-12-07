#include "app.hpp"

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int lcsLength(const vector<string> &left, const vector<string> &right) {
    int rows = static_cast<int>(left.size()) + 1;
    int cols = static_cast<int>(right.size()) + 1;
    vector<vector<int>> table(rows, vector<int>(cols, 0));
    for (int i = 1; i < rows; i += 1) {
        for (int j = 1; j < cols; j += 1) {
            if (left[i - 1] == right[j - 1]) {
                table[i][j] = table[i - 1][j - 1] + 1;
            } else if (table[i - 1][j] >= table[i][j - 1]) {
                table[i][j] = table[i - 1][j];
            } else {
                table[i][j] = table[i][j - 1];
            }
        }
    }
    return table[rows - 1][cols - 1];
}

int similarity(const vector<string> &left, const vector<string> &right, int &lcs,
               int &longest) {
    lcs = lcsLength(left, right);
    longest = static_cast<int>(max(left.size(), right.size()));
    return (10000 * lcs) / longest;
}

void findPairs(Store &store, int threshold, int limit) {
    struct Candidate {
        int first;
        int second;
        int score;
        int lcs;
        int longest;
    };
    vector<Block *> blocks = blocksById(store);
    vector<Candidate> pairs;
    for (size_t i = 0; i < blocks.size(); i += 1) {
        for (size_t j = i + 1; j < blocks.size(); j += 1) {
            int lcs = 0;
            int longest = 0;
            int score = similarity(blocks[i]->tokens, blocks[j]->tokens, lcs, longest);
            if (score >= threshold) {
                pairs.push_back(Candidate{blocks[i]->id, blocks[j]->id, score, lcs, longest});
            }
        }
    }
    sort(pairs.begin(), pairs.end(), [](const Candidate &left, const Candidate &right) {
        if (left.score != right.score) {
            return left.score > right.score;
        }
        if (left.first != right.first) {
            return left.first < right.first;
        }
        return left.second < right.second;
    });
    int shown = min(limit, static_cast<int>(pairs.size()));
    for (int index = 0; index < shown; index += 1) {
        const Candidate &pair = pairs[static_cast<size_t>(index)];
        cout << "PAIR " << pair.first << " " << pair.second << " " << pair.score << " "
             << pair.lcs << " " << pair.longest << "\n";
    }
    cout << "END " << shown << "\n";
}
