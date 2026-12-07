#include "app.hpp"

#include <algorithm>
#include <string>
#include <vector>

using namespace std;

bool matches(const Block &block, const string &prefix, long long minLine, long long maxLine) {
    if (block.line < minLine || block.line > maxLine) {
        return false;
    }
    if (prefix != "*" && block.file.compare(0, prefix.size(), prefix) != 0) {
        return false;
    }
    return true;
}

string formatBlock(const Block &block) {
    string snippet;
    for (size_t index = 0; index < block.tokens.size(); index += 1) {
        if (index > 0) {
            snippet += ",";
        }
        snippet += block.tokens[index];
    }
    return "BLOCK " + to_string(block.id) + " " + block.file + " " +
           to_string(block.line) + " " + to_string(block.tokens.size()) + " " + snippet;
}

vector<string> listBlocks(Store &store, const string &prefix, long long minLine,
                          long long maxLine) {
    vector<Block *> chosen;
    for (Block *block : blocksById(store)) {
        if (matches(*block, prefix, minLine, maxLine)) {
            chosen.push_back(block);
        }
    }
    sort(chosen.begin(), chosen.end(), [](Block *left, Block *right) {
        if (left->line != right->line) {
            return left->line < right->line;
        }
        if (left->file != right->file) {
            return left->file < right->file;
        }
        return left->id < right->id;
    });
    vector<string> lines;
    for (Block *block : chosen) {
        lines.push_back(formatBlock(*block));
    }
    lines.push_back("END " + to_string(chosen.size()));
    return lines;
}
