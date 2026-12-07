#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const std::string& operation, const std::string& ident,
                     const Snippet* before) {
    JournalEntry entry;
    entry.operation = operation;
    entry.ident = ident;
    if (before != nullptr) {
        entry.has_before = true;
        entry.before = *before;
    }
    entries.push_back(entry);
}

i64 Journal::depth() const {
    return static_cast<i64>(entries.size());
}

bool Journal::undo_one(Registry& registry) {
    if (entries.empty()) return false;
    JournalEntry entry = entries.back();
    entries.pop_back();
    if (entry.operation == "register") {
        registry.remove(entry.ident);
    } else if (entry.has_before) {
        registry.put(entry.before);
    }
    return true;
}

i64 Journal::rollback(Registry& registry, i64 steps) {
    i64 reverted = 0;
    while (reverted < steps && !entries.empty()) {
        undo_one(registry);
        reverted += 1;
    }
    return reverted;
}
