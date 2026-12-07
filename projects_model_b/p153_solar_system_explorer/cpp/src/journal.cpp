#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::recordAdd(const Entity &entity) {
    UndoEntry entry;
    entry.action = "add";
    entry.after = entity;
    entries_.push_back(entry);
}

void Journal::recordUpdate(const Entity &before, const Entity &after) {
    UndoEntry entry;
    entry.action = "update";
    entry.before = before;
    entry.after = after;
    entries_.push_back(entry);
}

void Journal::recordRemove(const Entity &entity) {
    UndoEntry entry;
    entry.action = "remove";
    entry.before = entity;
    entries_.push_back(entry);
}

size_t Journal::size() const {
    return entries_.size();
}

int Journal::rollback(Registry &registry, int steps) {
    int done = 0;
    while (done < steps && !entries_.empty()) {
        const UndoEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.action == "add") {
            registry.remove(entry.after.ident);
        } else if (entry.action == "remove") {
            registry.add(entry.before);
        } else {
            registry.replace(entry.before);
        }
        done += 1;
    }
    return done;
}
