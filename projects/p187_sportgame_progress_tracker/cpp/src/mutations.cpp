#include "app.hpp"

static HistRecord baseRecord(const std::string &kind, long long sid) {
  HistRecord record;
  record.kind = kind;
  record.sid = sid;
  record.hasOld = false;
  record.hasSnap = false;
  record.oldEntry.sid = 0;
  record.oldEntry.score = 0;
  record.oldEntry.minutes = 0;
  record.oldEntry.stat = 0;
  record.oldEntry.seq = 0;
  return record;
}

std::string addEntry(Tracker &tracker, const std::vector<std::string> &tokens) {
  long long sid = parseBounded(tokens[1], MIN_ID, MAX_ID);
  std::string sport = parseWord(tokens[2], "ERR SPORT", 12, false);
  std::string game = parseWord(tokens[3], "ERR GAME", 12, true);
  long long score = parseBounded(tokens[4], MIN_SCORE, MAX_SCORE);
  long long minutes = parseBounded(tokens[5], MIN_MINUTES, MAX_MINUTES);
  long long stat = parseBounded(tokens[6], MIN_STAT, MAX_STAT);

  if (findEntry(tracker, sid) != nullptr) {
    throw CommandError("ERR DUP");
  }
  if (isFull(tracker)) {
    throw CommandError("ERR FULL");
  }

  Entry entry;
  entry.sid = sid;
  entry.sport = sport;
  entry.game = game;
  entry.score = score;
  entry.minutes = minutes;
  entry.stat = stat;
  entry.seq = nextSeq(tracker);
  putEntry(tracker, entry);
  pushHistory(tracker, baseRecord("ADD", sid));
  return "OK ADD " + std::to_string(sid) + " " + std::to_string(compositeOf(entry));
}

std::string updateEntry(Tracker &tracker, const std::vector<std::string> &tokens) {
  long long sid = parseBounded(tokens[1], MIN_ID, MAX_ID);
  long long score = parseBounded(tokens[2], MIN_SCORE, MAX_SCORE);
  long long minutes = parseBounded(tokens[3], MIN_MINUTES, MAX_MINUTES);
  long long stat = parseBounded(tokens[4], MIN_STAT, MAX_STAT);

  Entry *entry = findEntry(tracker, sid);
  if (entry == nullptr) {
    throw CommandError("ERR NOTFOUND");
  }

  HistRecord record = baseRecord("UPD", sid);
  record.hasOld = true;
  record.oldEntry = *entry;
  entry->score = score;
  entry->minutes = minutes;
  entry->stat = stat;
  pushHistory(tracker, record);
  return "OK UPD " + std::to_string(sid) + " " + std::to_string(compositeOf(*entry));
}

std::string deleteEntry(Tracker &tracker, const std::vector<std::string> &tokens) {
  long long sid = parseBounded(tokens[1], MIN_ID, MAX_ID);
  Entry *entry = findEntry(tracker, sid);
  if (entry == nullptr) {
    throw CommandError("ERR NOTFOUND");
  }
  HistRecord record = baseRecord("DEL", sid);
  record.hasOld = true;
  record.oldEntry = *entry;
  dropEntry(tracker, sid);
  pushHistory(tracker, record);
  return "OK DEL " + std::to_string(sid);
}

std::string resetAll(Tracker &tracker) {
  std::map<long long, Entry> snap = snapshotStore(tracker);
  clearStore(tracker);
  HistRecord record = baseRecord("INIT", 0);
  record.hasSnap = true;
  record.snap = snap;
  pushHistory(tracker, record);
  return "OK INIT";
}
