#include "app.hpp"

using namespace std;

void History::push(const HistoryEntry &entry) {
  entries.push_back(entry);
  while (entries.size() > static_cast<size_t>(MAX_HISTORY)) {
    entries.erase(entries.begin());
  }
}

bool History::pop(HistoryEntry &out) {
  if (entries.empty()) {
    return false;
  }
  out = entries.back();
  entries.pop_back();
  return true;
}

void History::clear() {
  entries.clear();
}

string undo(Store &state, History &hist) {
  HistoryEntry entry;
  if (!hist.pop(entry)) {
    return "";
  }
  if (entry.kind == "ATHLETE") {
    remove_athlete(state, entry.id);
  } else if (entry.kind == "EXERCISE") {
    remove_exercise(state, entry.id);
  } else if (entry.kind == "INJURY") {
    remove_injury(state, entry.id);
  } else if (entry.kind == "PROGRESS") {
    Injury *record = get_injury(state, entry.id);
    if (record != NULL) {
      record->recovery = entry.prev1;
    }
  } else if (entry.kind == "ROUTINE") {
    Athlete *athlete = get_athlete(state, entry.id);
    if (athlete != NULL) {
      athlete->plan_secs = entry.prev1;
      athlete->plan_value = entry.prev2;
    }
  }
  return entry.kind;
}
