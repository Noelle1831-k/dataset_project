#include "app.hpp"

std::string undoLast(Tracker &tracker) {
  if (tracker.hist.empty()) {
    throw CommandError("ERR UNDO");
  }
  HistRecord record = tracker.hist.back();
  tracker.hist.pop_back();
  std::string kind = record.kind;
  long long sid = record.sid;

  if (kind == "ADD") {
    dropEntry(tracker, sid);
  } else if (kind == "DEL") {
    if (record.hasOld) {
      putEntry(tracker, record.oldEntry);
    }
  } else if (kind == "UPD") {
    if (record.hasOld) {
      putEntry(tracker, record.oldEntry);
    }
  } else if (kind == "INIT") {
    if (record.hasSnap) {
      restoreStore(tracker, record.snap);
    }
  } else {
    throw CommandError("ERR UNDO");
  }

  return "OK UNDO " + kind + " " + std::to_string(sid);
}

std::size_t historyDepth(const Tracker &tracker) {
  return tracker.hist.size();
}

bool canUndo(const Tracker &tracker) {
  return !tracker.hist.empty();
}

std::string describeRecord(const HistRecord &record) {
  return record.kind + ":" + std::to_string(record.sid);
}
