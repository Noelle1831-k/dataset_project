#include "app.hpp"

#include <string>
#include <vector>

using namespace std;

static Block makeBlock(int blockId, const string &file, long long line,
                       const vector<string> &tokens) {
    return Block{blockId, file, line, tokens};
}

string addBlock(Store &store, int blockId, const string &file, long long line,
                const vector<string> &tokens) {
    if (findBlock(store, blockId) != nullptr) {
        return "ERR DUP_ID";
    }
    Block block = makeBlock(blockId, file, line, tokens);
    if (!insertBlock(store, block)) {
        return "ERR CAPACITY";
    }
    recordHistory(store, "ADD", block);
    return "";
}

string updateBlock(Store &store, int blockId, const string &file, long long line,
                   const vector<string> &tokens) {
    Block *old = findBlock(store, blockId);
    if (old == nullptr) {
        return "ERR NOT_FOUND";
    }
    Block saved = cloneBlock(*old);
    recordHistory(store, "UPDATE", saved);
    replaceBlock(store, makeBlock(blockId, file, line, tokens));
    return "";
}

string deleteBlock(Store &store, int blockId) {
    Block *old = findBlock(store, blockId);
    if (old == nullptr) {
        return "ERR NOT_FOUND";
    }
    Block saved = cloneBlock(*old);
    removeBlock(store, blockId);
    recordHistory(store, "DELETE", saved);
    return "";
}
