#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

void Journal::clear() {
    frames.clear();
}

i64 Journal::size() const {
    return static_cast<i64>(frames.size());
}

void Journal::record(const Snapshot& snap) {
    frames.push_back(snap);
    if (static_cast<i64>(frames.size()) > JOURNAL_DEPTH) {
        frames.pop_front();
    }
}

bool Journal::replay(i64 count, Snapshot& out) {
    if (frames.empty()) {
        return false;
    }
    i64 take = count;
    if (take > size()) {
        take = size();
    }
    size_t keep = frames.size() - static_cast<size_t>(take);
    out = frames[keep];
    while (frames.size() > keep) {
        frames.pop_back();
    }
    return true;
}

}  // namespace engine
