#include "common.hpp"
using namespace std;
using namespace engine;

size_t Journal::revision() const {
    return entries_.size();
}

void Journal::record_add(const string& qid) {
    JournalEntry entry;
    entry.kind = "ADD";
    entry.qid = qid;
    entries_.push_back(entry);
}

void Journal::record_delete(const Quest& quest) {
    JournalEntry entry;
    entry.kind = "DELETE";
    entry.qid = quest.qid;
    entry.prior = quest;
    entry.has_prior = true;
    entries_.push_back(entry);
}

void Journal::record_modify(const Quest& quest) {
    JournalEntry entry;
    entry.kind = "MODIFY";
    entry.qid = quest.qid;
    entry.prior = quest;
    entry.has_prior = true;
    entries_.push_back(entry);
}

int Journal::rollback(int steps, Registry& registry) {
    const int restored = min(steps, static_cast<int>(entries_.size()));
    for (int count = 0; count < restored; ++count) {
        const JournalEntry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "ADD") {
            registry.remove(entry.qid);
        } else if (entry.kind == "DELETE") {
            registry.add(entry.prior);
        } else {
            registry.replace(entry.prior);
        }
    }
    return restored;
}
