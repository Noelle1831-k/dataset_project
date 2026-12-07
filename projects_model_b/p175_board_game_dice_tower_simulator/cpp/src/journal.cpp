#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::clear() {
    entries.clear();
}

void Journal::record(const Roll &roll) {
    entries.push_back(roll);
}

bool Journal::undo(Roll &out) {
    if (entries.empty()) {
        return false;
    }
    out = entries.back();
    entries.pop_back();
    return true;
}

size_t Journal::depth() const {
    return entries.size();
}

const Roll *Journal::last() const {
    return entries.empty() ? nullptr : &entries.back();
}

void Journal::replay(Registry &registry) const {
    if (!registry.is_ready()) {
        return;
    }
    Config config = registry.config;
    registry.reset(config);
    for (const Roll &entry : entries) {
        registry.add_roll(entry);
    }
}
