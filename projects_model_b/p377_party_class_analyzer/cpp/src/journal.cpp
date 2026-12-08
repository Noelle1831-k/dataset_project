#include "common.hpp"

namespace engine {

using namespace std;

namespace {

const size_t JOURNAL_LIMIT = 64;

}  // namespace

void Journal::record(const string &kind, const Member *before, const Member *after) {
    JournalEntry entry;
    entry.kind = kind;
    if (before != nullptr) {
        entry.before = *before;
        entry.has_before = true;
    }
    if (after != nullptr) {
        entry.after = *after;
        entry.has_after = true;
    }
    records.push_back(entry);
    if (records.size() > JOURNAL_LIMIT) {
        records.pop_front();
    }
    seq += 1;
}

size_t Journal::depth() const {
    return records.size();
}

bool Journal::empty() const {
    return records.empty();
}

string Journal::peek() const {
    if (records.empty()) {
        return "-";
    }
    return records.back().kind;
}

size_t Journal::undo(Registry &registry, size_t steps, string &last) {
    size_t done = 0;
    last = "-";
    while (done < steps && !records.empty()) {
        JournalEntry entry = records.back();
        records.pop_back();
        if (entry.kind == "REGISTER" && entry.has_after) {
            registry.discard(entry.after.ident);
        } else if (entry.kind == "UPDATE" && entry.has_before) {
            registry.replace(entry.before);
        } else if (entry.kind == "REMOVE" && entry.has_before) {
            registry.restore(entry.before);
        }
        done += 1;
        last = entry.kind;
    }
    return done;
}

}  // namespace engine
