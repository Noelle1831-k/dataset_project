#include "app.hpp"

Tracker newTracker() {
  Tracker tracker;
  tracker.seq = 0;
  return tracker;
}

long long nextSeq(Tracker &tracker) {
  tracker.seq += 1;
  return tracker.seq;
}

Entry *findEntry(Tracker &tracker, long long sid) {
  std::map<long long, Entry>::iterator it = tracker.entries.find(sid);
  if (it == tracker.entries.end()) {
    return nullptr;
  }
  return &it->second;
}

bool isFull(const Tracker &tracker) {
  return tracker.entries.size() >= MAX_ENTRIES;
}

void putEntry(Tracker &tracker, const Entry &entry) {
  tracker.entries[entry.sid] = entry;
}

void dropEntry(Tracker &tracker, long long sid) {
  tracker.entries.erase(sid);
}

std::map<long long, Entry> snapshotStore(const Tracker &tracker) {
  std::map<long long, Entry> snap;
  for (std::map<long long, Entry>::const_iterator it = tracker.entries.begin();
       it != tracker.entries.end(); ++it) {
    snap[it->first] = it->second;
  }
  return snap;
}

void restoreStore(Tracker &tracker, const std::map<long long, Entry> &snap) {
  tracker.entries.clear();
  for (std::map<long long, Entry>::const_iterator it = snap.begin();
       it != snap.end(); ++it) {
    tracker.entries[it->first] = it->second;
  }
}

void clearStore(Tracker &tracker) {
  tracker.entries.clear();
  tracker.hist.clear();
  tracker.seq = 0;
}

void pushHistory(Tracker &tracker, const HistRecord &record) {
  tracker.hist.push_back(record);
  while (tracker.hist.size() > MAX_HISTORY) {
    tracker.hist.erase(tracker.hist.begin());
  }
}
