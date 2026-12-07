#include "common.hpp"

namespace engine {
using namespace std;

void journal_record_register(Journal &journal, const string &id) {
    JournalEntry entry;
    entry.operation = "REGISTER";
    entry.id = id;
    journal.entries.push_back(entry);
}

void journal_record_update(Journal &journal, const Profile &before) {
    JournalEntry entry;
    entry.operation = "UPDATE";
    entry.id = before.id;
    entry.has_before = true;
    entry.before = before;
    journal.entries.push_back(entry);
}

void journal_record_remove(Journal &journal, const Profile &before) {
    JournalEntry entry;
    entry.operation = "REMOVE";
    entry.id = before.id;
    entry.has_before = true;
    entry.before = before;
    journal.entries.push_back(entry);
}

int journal_undo(Journal &journal, Registry &registry, int steps) {
    int undone = 0;
    while (undone < steps && !journal.entries.empty()) {
        JournalEntry entry = journal.entries.back();
        journal.entries.pop_back();
        if (entry.operation == "REGISTER") {
            registry_force_remove(registry, entry.id);
        } else if (entry.has_before) {
            registry_force_insert(registry, entry.before);
        }
        ++undone;
    }
    return undone;
}

size_t journal_remaining(const Journal &journal) {
    return journal.entries.size();
}

}  // namespace engine
