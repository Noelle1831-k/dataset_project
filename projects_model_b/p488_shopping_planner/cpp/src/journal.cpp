#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const unordered_map<string, Item> &state) {
    frames.push_back(state);
}

size_t Journal::size() const {
    return frames.size();
}

pair<unordered_map<string, Item>, int> Journal::rollback(i64 steps) {
    if (frames.empty()) {
        throw ProtocolError(Status::Empty);
    }
    if (steps < 1) {
        throw ProtocolError(Status::BadArg);
    }
    int applied = static_cast<int>(steps);
    if (static_cast<size_t>(steps) > frames.size()) {
        applied = static_cast<int>(frames.size());
    }
    size_t position = frames.size() - static_cast<size_t>(applied);
    unordered_map<string, Item> restored = frames[position];
    frames.resize(position);
    return make_pair(restored, applied);
}
