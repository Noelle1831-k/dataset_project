#include "app.hpp"

namespace history {

Journal newJournal() {
    Journal journal;
    journal.entries.reserve(static_cast<size_t>(limits::MAX_HISTORY));
    return journal;
}

void push(Journal &journal, const string &kind, const string &id, const Port &snapshot) {
    if (static_cast<int>(journal.entries.size()) >= limits::MAX_HISTORY) {
        journal.entries.erase(journal.entries.begin());
    }
    JournalEntry record;
    record.kind = kind;
    record.id = id;
    record.snapshot = snapshot;
    journal.entries.push_back(record);
}

size_t depth(const Journal &journal) {
    return journal.entries.size();
}

static void replay(Registry &reg, const JournalEntry &record) {
    if (record.kind == "ADD") {
        Port removed;
        store::removePort(reg, record.id, removed);
    } else if (record.kind == "DEL") {
        store::insertPort(reg, record.snapshot);
    } else {
        store::replacePort(reg, record.id, record.snapshot);
    }
}

vector<string> undo(Registry &reg, Journal &journal) {
    if (journal.entries.empty()) {
        return {"ERR EMPTY"};
    }
    JournalEntry record = journal.entries.back();
    journal.entries.pop_back();
    replay(reg, record);
    return {"OK UNDO " + record.kind};
}

}  // namespace history
