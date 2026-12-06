#include "app.hpp"

namespace {

const std::size_t MAX_DEPTH = 64;

}  // namespace

void History::push(const Snapshot &snap) {
    frames.push_back(snap);
    recorded += 1;
    while (frames.size() > MAX_DEPTH) {
        frames.erase(frames.begin());
    }
}

std::string History::undo(Store &store, ll steps) {
    if (steps < 1) {
        return "ERR ARG";
    }
    if (frames.empty()) {
        return "ERR EMPTY";
    }
    ll applied = 0;
    while (applied < steps && !frames.empty()) {
        Snapshot snap = frames.back();
        frames.pop_back();
        store.restore(snap);
        applied += 1;
    }
    ll remaining = static_cast<ll>(frames.size());
    return "OK UNDO " + std::to_string(applied) + " " + std::to_string(remaining);
}

std::size_t History::depth() const {
    return frames.size();
}

ll History::total() const {
    return recorded;
}
