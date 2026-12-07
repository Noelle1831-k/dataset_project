#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Journal::push(EntryKind kind, i64 rid, const Record *before, const Record *after) {
    Entry entry;
    entry.kind = kind;
    entry.rid = rid;
    if (before != nullptr) {
        entry.has_before = true;
        entry.before = *before;
    }
    if (after != nullptr) {
        entry.has_after = true;
        entry.after = *after;
    }
    entries_.push_back(entry);
}

bool Journal::invert(Registry &registry, const Entry &entry) {
    if (entry.kind == EntryKind::Register) {
        return registry.remove(entry.rid);
    }
    if (entry.kind == EntryKind::Update) {
        return entry.has_before && registry.replace(entry.before);
    }
    if (entry.kind == EntryKind::Remove) {
        return entry.has_before && registry.add(entry.before);
    }
    return false;
}

int Journal::rollback(Registry &registry, int limit) {
    int applied = 0;
    while (applied < limit && !entries_.empty()) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (invert(registry, entry)) {
            applied += 1;
        }
    }
    replays_ += applied;
    return applied;
}

string Journal::describe() const {
    string head = to_string(entries_.size()) + ":";
    size_t start = entries_.size() > 3 ? entries_.size() - 3 : 0;
    bool first = true;
    for (size_t index = start; index < entries_.size(); index += 1) {
        if (!first) {
            head += ",";
        }
        first = false;
        EntryKind kind = entries_[index].kind;
        if (kind == EntryKind::Register) {
            head += "REGISTER";
        } else if (kind == EntryKind::Update) {
            head += "UPDATE";
        } else {
            head += "REMOVE";
        }
    }
    if (first) {
        head += "-";
    }
    return head;
}

}  // namespace engine
