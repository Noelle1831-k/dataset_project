#include "common.hpp"
using namespace std;
using namespace engine;
void Journal::record(const string& kind, const string& rid, const Record* before) {
  JournalEntry entry;
  entry.kind = kind;
  entry.rid = rid;
  if (before != nullptr) {
    entry.before = clone_record(*before);
    entry.has_before = true;
  }
  entries.push_back(entry);
}
i64 Journal::undo(Registry& registry, i64 steps) {
  i64 undone = 0;
  while (!entries.empty() && undone < steps) {
    JournalEntry entry = entries.back();
    entries.pop_back();
    if (entry.kind == "LOG") registry.remove(entry.rid);
    else if (entry.has_before) registry.replace(entry.before);
    undone += 1;
  }
  return undone;
}
