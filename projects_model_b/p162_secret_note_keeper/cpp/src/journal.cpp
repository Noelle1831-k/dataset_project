#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

void Journal::record(JournalKind kind, const Note &note) {
    entries_.push_back(JournalEntry{kind, note});
}

size_t Journal::size() const {
    return entries_.size();
}

bool Journal::can_replay(int steps) const {
    return steps > 0 && static_cast<size_t>(steps) <= entries_.size();
}

bool Journal::pop(JournalEntry &entry) {
    if (entries_.empty()) return false;
    entry = entries_.back();
    entries_.pop_back();
    return true;
}

optional<JournalKind> Journal::last_kind() const {
    if (entries_.empty()) return nullopt;
    return entries_.back().kind;
}

void Journal::clear() {
    entries_.clear();
}

}  // namespace engine
