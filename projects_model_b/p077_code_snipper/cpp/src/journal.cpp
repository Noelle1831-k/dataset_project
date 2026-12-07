#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(i64 ident, bool existed, const Snippet &snippet) {
    if (entries_.size() >= static_cast<size_t>(JOURNAL_MAX)) fail(Status::Capacity);
    Snapshot entry;
    entry.ident = ident;
    entry.existed = existed;
    entry.snippet = snippet;
    entries_.push_back(entry);
}

bool Journal::take(i64 steps, vector<Snapshot> &out) {
    if (steps < 0 || static_cast<size_t>(steps) > entries_.size()) return false;
    out.clear();
    for (i64 count = 0; count < steps; ++count) {
        out.push_back(entries_.back());
        entries_.pop_back();
    }
    return true;
}

size_t Journal::length() const { return entries_.size(); }
void Journal::clear() { entries_.clear(); }
