#include "common.hpp"

using namespace std;
using namespace engine;

void Journal::push(const string &ident, const string &action, const Dataset &dataset) {
  Entry entry;
  entry.ident = ident;
  entry.action = action;
  entry.snapshot = dataset;
  entry.rows = static_cast<i64>(dataset.rows.size());
  entries.push_back(entry);
  if (entries.size() > 64) entries.erase(entries.begin());
}

bool Journal::pop(const string &ident, Entry &out) {
  for (int pos = static_cast<int>(entries.size()) - 1; pos >= 0; pos -= 1) {
    if (entries[pos].ident == ident) {
      out = entries[pos];
      entries.erase(entries.begin() + pos);
      return true;
    }
  }
  return false;
}

int Journal::depth(const string &ident) const {
  int count = 0;
  for (const auto &entry : entries) {
    if (entry.ident == ident) count += 1;
  }
  return count;
}

int Journal::total() const {
  return static_cast<int>(entries.size());
}
