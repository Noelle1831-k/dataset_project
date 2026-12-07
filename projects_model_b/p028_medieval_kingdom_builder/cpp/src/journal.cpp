#include "common.hpp"

using namespace std;

namespace engine {

void JournalLog::record(const Kingdom& realm) {
  entries.push_back(realm);
  while (entries.size() > limit) {
    entries.pop_front();
  }
}

size_t JournalLog::size() const {
  return entries.size();
}

bool JournalLog::restore(i64 steps, Kingdom& out) {
  if (steps < 1 || steps > static_cast<i64>(entries.size())) {
    return false;
  }
  size_t back = static_cast<size_t>(steps);
  out = entries[entries.size() - back];
  entries.erase(entries.end() - static_cast<ptrdiff_t>(back), entries.end());
  return true;
}

void JournalLog::clear() {
  entries.clear();
}

}  // namespace engine
