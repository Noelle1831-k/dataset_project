#include "common.hpp"

namespace engine {
using namespace std;

namespace {
string cell_key(int row, int col) {
    return to_string(row) + ":" + to_string(col);
}
}

int Registry::add(int row, int col) {
    if (static_cast<int>(blocks_.size()) >= MAX_BLOCKS || at(row, col) != 0) {
        return 0;
    }
    int block_id = next_id_;
    next_id_ += 1;
    blocks_[block_id] = Pos(row, col);
    cells_[cell_key(row, col)] = block_id;
    return block_id;
}

int Registry::at(int row, int col) const {
    auto found = cells_.find(cell_key(row, col));
    return found == cells_.end() ? 0 : found->second;
}

Pos Registry::position(int block_id) const {
    auto found = blocks_.find(block_id);
    return found == blocks_.end() ? Pos(-1, -1) : found->second;
}

int Registry::count() const {
    return static_cast<int>(blocks_.size());
}

vector<int> Registry::all_ids() const {
    vector<int> ids;
    for (const auto& item : blocks_) {
        ids.push_back(item.first);
    }
    sort(ids.begin(), ids.end());
    return ids;
}

void Registry::move_chain(const vector<int>& ids, int dr, int dc) {
    for (int block_id : ids) {
        Pos pos = blocks_[block_id];
        cells_.erase(cell_key(pos.first, pos.second));
    }
    for (int block_id : ids) {
        Pos& pos = blocks_[block_id];
        pos.first += dr;
        pos.second += dc;
    }
    for (int block_id : ids) {
        Pos pos = blocks_[block_id];
        cells_[cell_key(pos.first, pos.second)] = block_id;
    }
}

RegistrySnapshot Registry::snapshot() const {
    RegistrySnapshot snap;
    snap.next_id = next_id_;
    vector<int> ids = all_ids();
    for (int block_id : ids) {
        snap.rows.push_back(make_pair(block_id, blocks_.at(block_id)));
    }
    return snap;
}

void Registry::restore(const RegistrySnapshot& snap) {
    blocks_.clear();
    cells_.clear();
    next_id_ = snap.next_id;
    for (const auto& item : snap.rows) {
        blocks_[item.first] = item.second;
        cells_[cell_key(item.second.first, item.second.second)] = item.first;
    }
}
}
