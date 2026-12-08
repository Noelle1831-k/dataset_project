#include "common.hpp"

using namespace std;
using namespace engine;

void engine::jrn_record(Journal &journal, const string &op,
                        const string &ident, bool present,
                        const Timer &before) {
  JournalEntry entry;
  entry.op = op;
  entry.ident = ident;
  entry.present = present;
  entry.before = before;
  journal.entries.push_back(entry);
}

size_t engine::jrn_size(const Journal &journal) {
  return journal.entries.size();
}

bool engine::jrn_take(Journal &journal, i64 count,
                      vector<JournalEntry> &batch) {
  if (count <= 0 || static_cast<size_t>(count) > journal.entries.size()) {
    return false;
  }
  size_t offset = journal.entries.size() - static_cast<size_t>(count);
  batch.assign(journal.entries.begin() + static_cast<long>(offset),
               journal.entries.end());
  journal.entries.erase(journal.entries.begin() + static_cast<long>(offset),
                        journal.entries.end());
  return true;
}
