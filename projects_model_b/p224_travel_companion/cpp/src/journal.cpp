#include "common.hpp"

using namespace std;

namespace engine {

JournalEntry::JournalEntry() : id(0), has_before(false), has_after(false) {}

JournalLog::JournalLog() {}

size_t JournalLog::depth() const {
  return entries.size();
}

void JournalLog::record_add(const Trip &trip) {
  JournalEntry entry;
  entry.kind = "ADD";
  entry.id = trip.id;
  entry.has_after = true;
  entry.after = trip;
  entries.push_back(entry);
}

void JournalLog::record_patch(const Trip &before, const Trip &after) {
  JournalEntry entry;
  entry.kind = "PATCH";
  entry.id = before.id;
  entry.has_before = true;
  entry.has_after = true;
  entry.before = before;
  entry.after = after;
  entries.push_back(entry);
}

void JournalLog::record_del(const Trip &trip) {
  JournalEntry entry;
  entry.kind = "DEL";
  entry.id = trip.id;
  entry.has_before = true;
  entry.before = trip;
  entries.push_back(entry);
}

bool JournalLog::pop(JournalEntry &out) {
  if (entries.empty()) {
    return false;
  }
  out = entries.back();
  entries.pop_back();
  return true;
}

void JournalLog::clear() {
  entries.clear();
}

}  // namespace engine
