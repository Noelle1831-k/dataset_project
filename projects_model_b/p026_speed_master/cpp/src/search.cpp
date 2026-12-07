#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool entryLess(const Entry &left, const Entry &right) {
  if (left.best != right.best) {
    return left.best < right.best;
  }
  return left.car < right.car;
}

}  // namespace

vector<Entry> engine::rankEntries(const Registry &registry, const string &trackId, i64 limit) {
  map<string, i64> table;
  for (const Lap &lap : registry.lapsOnTrack(trackId)) {
    auto slot = table.find(lap.car);
    if (slot == table.end()) {
      table[lap.car] = lap.time;
    } else if (lap.time < slot->second) {
      slot->second = lap.time;
    }
  }
  vector<Entry> entries;
  for (const auto &pair : table) {
    Entry entry;
    entry.car = pair.first;
    entry.best = pair.second;
    entries.push_back(entry);
  }
  sort(entries.begin(), entries.end(), entryLess);
  if (static_cast<i64>(entries.size()) > limit) {
    entries.resize(static_cast<size_t>(limit));
  }
  return entries;
}

vector<string> engine::formatRank(const Registry &registry, const string &trackId,
                                  const vector<Entry> &entries) {
  map<string, i64> counts;
  for (const Lap &lap : registry.lapsOnTrack(trackId)) {
    counts[lap.car] += 1;
  }
  vector<string> lines;
  i64 position = 1;
  for (const Entry &entry : entries) {
    lines.push_back("RANK pos=" + to_string(position) + " car=" + entry.car +
                    " best=" + to_string(entry.best) + " laps=" + to_string(counts[entry.car]));
    position += 1;
  }
  return lines;
}

vector<Lap> engine::scanWithin(const Registry &registry, const string &trackId, i64 ceiling) {
  vector<Lap> selected;
  for (const Lap &lap : registry.lapsOnTrack(trackId)) {
    if (lap.time <= ceiling) {
      selected.push_back(lap);
    }
  }
  return selected;
}
