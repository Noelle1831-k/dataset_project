#include "common.hpp"

using namespace std;

namespace engine {

namespace {

const size_t MAX_HISTORY = 4096;

}  // namespace

void JournalLog::record(const string &op, const vector<Job> &rows) {
  if (entries.size() >= MAX_HISTORY) {
    entries.erase(entries.begin());
  }
  JournalEntry entry;
  entry.op = op;
  entry.rows = rows;
  entries.push_back(entry);
}

i64 JournalLog::depth() const {
  return static_cast<i64>(entries.size());
}

vector<Job> JournalLog::replay(i64 steps) {
  size_t count = static_cast<size_t>(steps);
  size_t from = entries.size() - count;
  vector<Job> rows = entries[from].rows;
  entries.erase(entries.begin() + static_cast<ptrdiff_t>(from), entries.end());
  return rows;
}

string JournalLog::last_op() const {
  if (entries.empty()) {
    return "none";
  }
  return entries.back().op;
}

map<string, i64> JournalLog::tally() const {
  map<string, i64> counts;
  for (const JournalEntry &entry : entries) {
    counts[entry.op] += 1;
  }
  return counts;
}

}  // namespace engine
