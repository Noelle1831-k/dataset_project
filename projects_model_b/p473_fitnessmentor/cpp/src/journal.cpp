#include "common.hpp"
using namespace std;
using namespace engine;

void Journal::recordProfile(const Profile *profile, const string &user) {
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::ProfileSnapshot;
    entry.user = user;
    entry.hadOld = profile != nullptr;
    if (profile != nullptr) {
        entry.oldProfile = cloneProfile(*profile);
    }
    entries.push_back(entry);
}

void Journal::recordLibrary(size_t count) {
    JournalEntry entry;
    entry.kind = JournalEntry::Kind::LibrarySnapshot;
    entry.libraryCount = count;
    entries.push_back(entry);
}

size_t Journal::depth() const {
    return entries.size();
}

size_t Journal::rollback(Registry &registry, size_t steps) {
    size_t restored = 0;
    while (restored < steps && !entries.empty()) {
        JournalEntry entry = entries.back();
        entries.pop_back();
        if (entry.kind == JournalEntry::Kind::LibrarySnapshot) {
            registry.truncateExercises(entry.libraryCount);
        } else if (entry.hadOld) {
            registry.upsertProfile(entry.oldProfile);
        } else {
            registry.removeProfile(entry.user);
        }
        ++restored;
    }
    return restored;
}
