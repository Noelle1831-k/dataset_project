#include "common.hpp"

namespace engine {
using namespace std;

void Journal::append(const Parsed &parsed) {
    JournalEntry entry;
    entry.cmd = parsed.cmd;
    entry.args = parsed.args;
    entries_.push_back(entry);
}

size_t Journal::size() const {
    return entries_.size();
}

vector<JournalEntry> Journal::rollback(int count) {
    size_t removed = static_cast<size_t>(count);
    entries_.erase(entries_.end() - static_cast<long>(removed), entries_.end());
    return entries_;
}

void Journal::clear() {
    entries_.clear();
}
} // namespace engine
