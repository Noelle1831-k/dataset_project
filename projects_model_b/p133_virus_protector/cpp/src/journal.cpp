#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::push(const string &operation, const string &id,
                   const Snapshot &before) {
    Snapshot safe = before;
    if (before.exists) safe.value = clone_threat(before.value);
    entries_.push_back(Entry{operation, id, safe});
}

int Journal::depth() const {
    return static_cast<int>(entries_.size());
}

int Journal::rollback(Registry &repo, int requested) {
    const int applied = min(requested, depth());
    for (int index = 0; index < applied; ++index) {
        const Entry entry = entries_.back();
        entries_.pop_back();
        if (!entry.before.exists) {
            repo.remove(entry.id);
        } else {
            repo.replace(clone_threat(entry.before.value));
        }
    }
    return applied;
}
