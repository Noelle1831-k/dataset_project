#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void JournalLog::push(const string& id, const Record* before) {
    Entry entry;
    entry.id = id;
    entry.existed = before != nullptr;
    if (before != nullptr) {
        entry.before = *before;
    }
    entries_.push_back(entry);
}

int JournalLog::size() const {
    return static_cast<int>(entries_.size());
}

bool JournalLog::empty() const {
    return entries_.empty();
}

void JournalLog::rollback(Registry& registry, int steps) {
    for (int index = 0; index < steps; ++index) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.existed) {
            registry.put(entry.before);
        } else {
            registry.erase(entry.id);
        }
    }
}

}  // namespace engine
