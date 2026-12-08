#include "common.hpp"
using namespace std;
namespace engine {

void Journal::recordProvider(size_t index) {
    JournalEntry entry;
    entry.kind = 1;
    entry.index = index;
    entries.push_back(entry);
}

void Journal::recordDiscount(size_t index, i64 oldDiscount) {
    JournalEntry entry;
    entry.kind = 2;
    entry.index = index;
    entry.oldDiscount = oldDiscount;
    entries.push_back(entry);
}

void Journal::recordQuotes(size_t oldCount) {
    JournalEntry entry;
    entry.kind = 3;
    entry.oldCount = oldCount;
    entries.push_back(entry);
}

bool Journal::pop(JournalEntry &entry) {
    if (entries.empty()) return false;
    entry = entries.back();
    entries.pop_back();
    return true;
}

size_t Journal::count() const {
    return entries.size();
}
}  // namespace engine
