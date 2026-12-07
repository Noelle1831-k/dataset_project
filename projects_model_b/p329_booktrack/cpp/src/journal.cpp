#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::recordProfile(const string &user, const Profile *old) {
    Change change;
    change.kind = "profile";
    change.user = user;
    if (old != nullptr) {
        change.hasProfile = true;
        change.profile = *old;
    }
    records_.push_back(change);
}

void Journal::recordEntry(const string &kind, const Entry *old, const Entry *current) {
    const Entry *snapshot = old != nullptr ? old : current;
    if (snapshot == nullptr) {
        return;
    }
    Change change;
    change.kind = kind;
    change.user = snapshot->user;
    change.hasEntry = true;
    change.entry = *snapshot;
    records_.push_back(change);
}

bool Journal::undo(Registry &registry) {
    if (records_.empty()) {
        return false;
    }
    Change change = records_.back();
    records_.pop_back();
    if (change.kind == "profile") {
        if (change.hasProfile) {
            registry.putProfile(change.profile);
        } else {
            registry.removeProfile(change.user);
        }
    } else if (change.kind == "add") {
        registry.removeEntry(change.entry.user, change.entry.book);
    } else {
        registry.putEntry(change.entry);
    }
    return true;
}

size_t Journal::size() const {
    return records_.size();
}
