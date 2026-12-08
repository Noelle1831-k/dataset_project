#include "common.hpp"

using namespace std;
using namespace engine;

JournalLog::JournalLog(int capacity) : capacity_(capacity) {}

void JournalLog::record(const Registry &registry) {
    stack_.push_back(registry.snapshot());
    if (static_cast<int>(stack_.size()) > capacity_) {
        stack_.erase(stack_.begin());
    }
}

int JournalLog::depth() const {
    return static_cast<int>(stack_.size());
}

int JournalLog::rollback(Registry &registry, int steps) {
    if (stack_.empty()) {
        return -1;
    }
    int applied = 0;
    while (applied < steps && !stack_.empty()) {
        RegistryState snap = stack_.back();
        stack_.pop_back();
        registry.restore(snap);
        ++applied;
    }
    return applied;
}
