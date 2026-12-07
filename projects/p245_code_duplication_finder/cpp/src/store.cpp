#include "app.hpp"

#include <algorithm>
#include <vector>

using namespace std;

Store newStore() {
    Store store;
    return store;
}

Block cloneBlock(const Block &block) {
    return Block{block.id, block.file, block.line, block.tokens};
}

Block *findBlock(Store &store, int blockId) {
    for (Block &block : store.blocks) {
        if (block.id == blockId) {
            return &block;
        }
    }
    return nullptr;
}

bool insertBlock(Store &store, const Block &block) {
    if (static_cast<int>(store.blocks.size()) >= MAX_BLOCKS) {
        return false;
    }
    store.blocks.push_back(block);
    return true;
}

bool removeBlock(Store &store, int blockId) {
    for (size_t index = 0; index < store.blocks.size(); index += 1) {
        if (store.blocks[index].id == blockId) {
            store.blocks.erase(store.blocks.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

bool replaceBlock(Store &store, const Block &block) {
    for (Block &current : store.blocks) {
        if (current.id == block.id) {
            current = block;
            return true;
        }
    }
    return false;
}

vector<Block *> blocksById(Store &store) {
    vector<Block *> ordered;
    for (Block &block : store.blocks) {
        ordered.push_back(&block);
    }
    sort(ordered.begin(), ordered.end(), [](Block *left, Block *right) {
        return left->id < right->id;
    });
    return ordered;
}
