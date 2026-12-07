#include "common.hpp"

using namespace std;
using namespace engine;

void JournalLog::recordRestore(const Threat& previous) {
  entries_.push_back({"restore", previous.id, cloneThreat(previous)});
}

void JournalLog::recordDelete(const Threat& previous) {
  entries_.push_back({"delete", previous.id, cloneThreat(previous)});
}

size_t JournalLog::depth() const {
  return entries_.size();
}

pair<int, int> JournalLog::rollback(Registry& registry, int count) {
  int applied = 0;
  while (applied < count && !entries_.empty()) {
    JournalEntry entry = entries_.back();
    entries_.pop_back();
    if (entry.kind == "restore") {
      registry.put(cloneThreat(entry.previous));
    } else {
      registry.remove(entry.id);
    }
    applied += 1;
  }
  return {applied, static_cast<int>(entries_.size())};
}
