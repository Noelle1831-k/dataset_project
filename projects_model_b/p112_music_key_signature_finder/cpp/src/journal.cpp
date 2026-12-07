#include "common.hpp"

namespace engine {
using namespace std;

void Journal::record(const string& kind, const Track* prior, bool existed,
                     i64 revision, const string& id) {
    JournalEntry entry;
    entry.kind = kind;
    entry.existed = existed;
    entry.priorRevision = revision;
    entry.id = id;
    if (prior != nullptr) {
        entry.prior = *prior;
        if (entry.id.empty()) entry.id = prior->id;
    }
    entries_.push_back(entry);
}

size_t Journal::depth() const { return entries_.size(); }

i64 Journal::rollback(Registry& registry, int steps) {
    if (steps < 1 || static_cast<size_t>(steps) > entries_.size())
        throw CliError{Status::Range, "steps=" + to_string(steps)};
    i64 restoredRevision = registry.revision();
    for (int index = 0; index < steps; ++index) {
        JournalEntry entry = entries_.back();
        entries_.pop_back();
        restoredRevision = entry.priorRevision;
        if (!entry.existed) registry.drop(entry.id);
        else registry.replace(entry.prior);
    }
    registry.setRevision(restoredRevision);
    return restoredRevision;
}

string Journal::lastKind() const {
    return entries_.empty() ? string() : entries_.back().kind;
}
}
