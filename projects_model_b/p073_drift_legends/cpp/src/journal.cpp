#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::record(const string &operation, const Registry &registry) {
    Entry entry;
    entry.operation = operation;
    entry.state = registry.snapshot();
    entries.push_back(entry);
}

size_t Journal::depth() const {
    return entries.size();
}

int Journal::rollback(Registry &registry, int steps) {
    int applied = 0;
    while (applied < steps && !entries.empty()) {
        registry.restore(entries.back().state);
        entries.pop_back();
        applied += 1;
    }
    return applied;
}
