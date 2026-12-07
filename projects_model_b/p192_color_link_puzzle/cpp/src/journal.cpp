#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    records_.clear();
}

int Journal::depth() const {
    return static_cast<int>(records_.size());
}

bool Journal::has_history() const {
    return !records_.empty();
}

string Journal::latest_chain_id() const {
    return records_.empty() ? "NONE" : records_.back().chain_id;
}

void Journal::record(const Board &board, const string &chain_id) {
    records_.push_back({board, chain_id});
}

Board Journal::replay(Registry &registry) {
    Entry entry = records_.back();
    records_.pop_back();
    registry.remove_last(entry.chain_id);
    return entry.board;
}
