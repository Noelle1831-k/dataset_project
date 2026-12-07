#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::has(const string& sid) const {
  return entries.find(sid) != entries.end();
}

Entry* Registry::find(const string& sid) {
  auto slot = entries.find(sid);
  if (slot == entries.end()) {
    return nullptr;
  }
  return &slot->second;
}

const Entry* Registry::find(const string& sid) const {
  auto slot = entries.find(sid);
  if (slot == entries.end()) {
    return nullptr;
  }
  return &slot->second;
}

i64 Registry::seqOf(const string& sid) const {
  auto slot = order.find(sid);
  if (slot == order.end()) {
    return 0;
  }
  return slot->second;
}

size_t Registry::size() const {
  return entries.size();
}

bool Registry::full() const {
  return static_cast<i64>(entries.size()) >= MAX_ENTRIES;
}

bool Registry::add(const Entry& entry, i64 seq) {
  if (has(entry.sid)) {
    return false;
  }
  i64 slot = seq;
  if (slot < 0) {
    slot = nextSeq;
    nextSeq += 1;
  } else if (nextSeq <= slot) {
    nextSeq = slot + 1;
  }
  entries[entry.sid] = entry;
  order[entry.sid] = slot;
  counters["log"] += 1;
  return true;
}

bool Registry::replace(const Entry& entry, i64 seq) {
  if (!has(entry.sid)) {
    return false;
  }
  entries[entry.sid] = entry;
  if (seq >= 0) {
    order[entry.sid] = seq;
  }
  counters["update"] += 1;
  return true;
}

bool Registry::remove(const string& sid) {
  if (!has(sid)) {
    return false;
  }
  entries.erase(sid);
  order.erase(sid);
  counters["remove"] += 1;
  return true;
}

vector<Entry> Registry::allEntries() const {
  vector<pair<string, i64>> pairs(order.begin(), order.end());
  sort(pairs.begin(), pairs.end(),
       [](const pair<string, i64>& left, const pair<string, i64>& right) {
         return left.second < right.second;
       });
  vector<Entry> rows;
  rows.reserve(pairs.size());
  for (const auto& pair : pairs) {
    const Entry* entry = find(pair.first);
    if (entry != nullptr) {
      rows.push_back(*entry);
    }
  }
  return rows;
}

vector<string> Registry::renderIndex() const {
  vector<string> rows;
  for (const auto& pair : order) {
    rows.push_back("IDX " + pair.first + " " + to_string(pair.second));
  }
  sort(rows.begin(), rows.end());
  return rows;
}

}  // namespace engine
