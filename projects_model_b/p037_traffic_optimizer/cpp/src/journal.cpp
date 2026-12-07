#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::remember(const Registry &registry) {
    stack_.push_back(registry.snapshot());
    if (stack_.size() > 1000) stack_.erase(stack_.begin());
}

void Journal::discard() {
    if (!stack_.empty()) stack_.pop_back();
}

vector<string> Journal::rollback(Registry &registry, i64 steps) {
    if (steps <= 0) throw runtime_error("ARG");
    if (steps > static_cast<i64>(stack_.size())) throw runtime_error("NO_HISTORY");
    map<string, Road> state;
    for (i64 index = 0; index < steps; ++index) {
        state = stack_.back();
        stack_.pop_back();
    }
    registry.restore(state);
    return {"OK ROLLBACK steps=" + to_string(steps) +
            " roads=" + to_string(registry.counts().total)};
}
