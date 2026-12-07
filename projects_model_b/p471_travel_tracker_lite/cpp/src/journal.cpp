#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::record(const string &id, bool present, const Trip &before) {
  if (entries.size() >= LIMIT) {
    entries.pop_front();
  }
  Entry entry;
  entry.tripId = id;
  entry.present = present;
  entry.before = before;
  entries.push_back(entry);
}

size_t Journal::size() const { return entries.size(); }

i64 Journal::rollback(i64 count, Registry &registry) {
  if (count <= 0) {
    throw Problem("RANGE");
  }
  if (static_cast<size_t>(count) > entries.size()) {
    throw Problem("EMPTY");
  }
  for (i64 step = 0; step < count; ++step) {
    Entry entry = entries.back();
    entries.pop_back();
    if (!entry.present) {
      registry.remove(entry.tripId);
    } else {
      registry.put(entry.before);
    }
  }
  return count;
}
