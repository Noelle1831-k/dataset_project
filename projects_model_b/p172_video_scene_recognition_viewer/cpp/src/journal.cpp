#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::record(const string &action, const Registry &registry) {
    Frame frame;
    frame.action = action;
    frame.state = registry.snapshot();
    frames_.push_back(frame);
}

size_t JournalLog::depth() const {
    return frames_.size();
}

int JournalLog::rewind(Registry &registry, i64 steps) {
    int applied = 0;
    while (static_cast<i64>(applied) < steps && !frames_.empty()) {
        Frame frame = frames_.back();
        frames_.pop_back();
        registry.restore(frame.state);
        applied += 1;
    }
    return applied;
}

string JournalLog::last_action() const {
    if (frames_.empty()) {
        return "NONE";
    }
    return frames_.back().action;
}
