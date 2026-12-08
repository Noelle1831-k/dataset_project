#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

void Registry::clear() {
    index_.clear();
    order_.clear();
}

void Registry::add(const Block& block) {
    index_[block.id] = block;
    order_.push_back(block.id);
}

bool Registry::has(int id) const {
    return index_.find(id) != index_.end();
}

Block* Registry::find(int id) {
    auto found = index_.find(id);
    return found == index_.end() ? nullptr : &found->second;
}

const Block* Registry::find(int id) const {
    auto found = index_.find(id);
    return found == index_.end() ? nullptr : &found->second;
}

vector<Block> Registry::all() const {
    vector<Block> result;
    for (int id : order_) result.push_back(index_.at(id));
    return result;
}

vector<Block> Registry::placed() const {
    vector<Block> result;
    for (const auto& entry : index_) {
        if (entry.second.status == "placed") result.push_back(entry.second);
    }
    return result;
}

int Registry::coverage() const {
    int total = 0;
    for (const auto& block : placed()) total += block.area;
    return total;
}

int Registry::placedCount() const {
    int total = 0;
    for (const auto& entry : index_) if (entry.second.status == "placed") total++;
    return total;
}

int Registry::removedCount() const {
    int total = 0;
    for (const auto& entry : index_) if (entry.second.status == "removed") total++;
    return total;
}

set<pair<int, int>> Registry::occupied(int ignoreId) const {
    set<pair<int, int>> cells;
    for (const auto& block : placed()) {
        if (block.id == ignoreId) continue;
        for (const auto& cell : footprint(block.kind, block.rot, block.row, block.col)) {
            cells.insert(cell);
        }
    }
    return cells;
}

void Registry::restore(const vector<Block>& blocks) {
    clear();
    for (const auto& block : blocks) add(block);
}

} // namespace engine
