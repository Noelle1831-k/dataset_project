#include "common.hpp"
using namespace std;
using namespace engine;

namespace engine {

size_t Registry::size() const { return items.size(); }

bool Registry::contains(const std::string &id) const { return items.count(id) != 0; }

const Match &Registry::get(const std::string &id) const {
  const auto found = items.find(id);
  if (found == items.end()) throw ProtocolError("NOT_FOUND");
  return found->second;
}

void Registry::add(const Match &match) {
  if (items.count(match.id) != 0) throw ProtocolError("DUPLICATE");
  if (items.size() >= 64) throw ProtocolError("LIMIT");
  items.emplace(match.id, match);
  leagues[match.league].insert(match.id);
  status_counts[match.status] += 1;
}

Match Registry::replace(const Match &match) {
  const Match old = get(match.id);
  auto league_it = leagues.find(old.league);
  if (league_it != leagues.end()) {
    league_it->second.erase(match.id);
    if (league_it->second.empty()) leagues.erase(league_it);
  }
  status_counts[old.status] -= 1;
  items[match.id] = match;
  leagues[match.league].insert(match.id);
  status_counts[match.status] += 1;
  return match;
}

Match Registry::remove(const std::string &id) {
  const Match old = get(id);
  items.erase(id);
  auto league_it = leagues.find(old.league);
  if (league_it != leagues.end()) {
    league_it->second.erase(id);
    if (league_it->second.empty()) leagues.erase(league_it);
  }
  status_counts[old.status] -= 1;
  return old;
}

vector<Match> Registry::all() const {
  vector<Match> values;
  values.reserve(items.size());
  for (const auto &entry : items) values.push_back(entry.second);
  sort(values.begin(), values.end(), [](const Match &left, const Match &right) {
    return left.id < right.id;
  });
  return values;
}

vector<Match> Registry::snapshot() const { return all(); }

void Registry::restore(const vector<Match> &snapshot) {
  items.clear();
  leagues.clear();
  status_counts.clear();
  for (const Match &match : snapshot) add(match);
}

}  // namespace engine
