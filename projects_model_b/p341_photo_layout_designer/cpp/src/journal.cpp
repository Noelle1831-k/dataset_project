#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

Journal::Journal(int cap) : cap_(cap) {}

int Journal::record(const string &layout_id, const string &kind,
                    const unordered_map<string, Frame> &frames) {
    deque<Snapshot> &stack = stacks_[layout_id];
    Snapshot snap;
    snap.kind = kind;
    snap.frames = frames;
    stack.push_back(std::move(snap));
    if (static_cast<int>(stack.size()) > cap_) {
        stack.pop_front();
    }
    return static_cast<int>(stack.size());
}

bool Journal::undo(const string &layout_id, Snapshot &out) {
    auto it = stacks_.find(layout_id);
    if (it == stacks_.end() || it->second.empty()) {
        return false;
    }
    out = std::move(it->second.back());
    it->second.pop_back();
    return true;
}

int Journal::depth(const string &layout_id) const {
    auto it = stacks_.find(layout_id);
    if (it == stacks_.end()) {
        return 0;
    }
    return static_cast<int>(it->second.size());
}

void Journal::forget(const string &layout_id) {
    stacks_.erase(layout_id);
}

}  // namespace engine
