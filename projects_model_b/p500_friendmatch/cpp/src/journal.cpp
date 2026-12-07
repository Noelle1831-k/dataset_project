#include "common.hpp"
using namespace std;
namespace engine {
void Journal::record(const string& kind, const string& pid, const Profile* before) {
    if (entries_.size() >= 10000) entries_.pop_front();
    JournalEntry entry;
    entry.kind = kind;
    entry.pid = pid;
    entry.has_before = before != nullptr;
    if (before != nullptr) entry.before = *before;
    entries_.push_back(entry);
}
int Journal::depth() const { return static_cast<int>(entries_.size()); }
bool Journal::pop(JournalEntry& out) {
    if (entries_.empty()) return false;
    out = entries_.back();
    entries_.pop_back();
    return true;
}
void Journal::clear() { entries_.clear(); }
}
