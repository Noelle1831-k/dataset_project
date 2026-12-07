#include "app.hpp"

using namespace std;

namespace urb {

History::History() {
    entries.clear();
}

void History::clear() {
    entries.clear();
}

int History::depth() const {
    return static_cast<int>(entries.size());
}

void History::recordCreate(const District &snap) {
    Entry entry;
    entry.create = true;
    entry.snap = snap;
    entries.push_back(entry);
    if (static_cast<int>(entries.size()) > UNDO_MAX) {
        entries.erase(entries.begin());
    }
}

void History::recordUpdate(const District &snap) {
    Entry entry;
    entry.create = false;
    entry.snap = snap;
    entries.push_back(entry);
    if (static_cast<int>(entries.size()) > UNDO_MAX) {
        entries.erase(entries.begin());
    }
}

int History::undo(int count, World &world) {
    int applied = 0;
    while (applied < count && !entries.empty()) {
        Entry entry = entries.back();
        entries.pop_back();
        if (entry.create) {
            world.remove(entry.snap.id);
        } else {
            District *node = world.find(entry.snap.id);
            if (node != NULL) {
                *node = entry.snap;
            }
        }
        applied += 1;
        world.tick -= 1;
    }
    return applied;
}

}  // namespace urb
