#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const std::string &cid, const Snapshot &snap) {
  stacks[cid].push_back(snap);
}

bool JournalLog::replay(const std::string &cid, Snapshot &out) {
  auto it = stacks.find(cid);
  if (it == stacks.end() || it->second.empty()) {
    return false;
  }
  out = it->second.back();
  it->second.pop_back();
  return true;
}

size_t JournalLog::depth(const std::string &cid) const {
  auto it = stacks.find(cid);
  if (it == stacks.end()) {
    return 0;
  }
  return it->second.size();
}

size_t JournalLog::total_depth() const {
  size_t total = 0;
  for (const auto &entry : stacks) {
    total += entry.second.size();
  }
  return total;
}

string JournalLog::busiest() const {
  string best_id;
  size_t best_depth = 0;
  for (const auto &entry : stacks) {
    if (entry.second.size() > best_depth) {
      best_depth = entry.second.size();
      best_id = entry.first;
    }
  }
  return best_id;
}

} // namespace engine
