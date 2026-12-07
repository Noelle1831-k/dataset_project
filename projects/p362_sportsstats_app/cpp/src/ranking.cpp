#include "app.hpp"

#include <algorithm>
#include <utility>

Totals player_totals(const Player &player) {
  Totals totals;
  totals.points = 0;
  totals.minutes = 0;
  totals.assists = 0;
  std::map<int, Record>::const_iterator it = player.recs.begin();
  while (it != player.recs.end()) {
    const Record &rec = it->second;
    totals.points += rec.points;
    totals.minutes += rec.minutes;
    totals.assists += rec.assists;
    ++it;
  }
  totals.eff = totals.points * 2 + totals.assists * 3;
  totals.eff += totals.minutes / 10;
  return totals;
}

static bool rank_compare(const std::pair<int, int> &left, const std::pair<int, int> &right) {
  if (left.first != right.first) {
    return left.first > right.first;
  }
  return left.second < right.second;
}

std::vector<std::string> cmd_rank(const Store &state,
                                  const std::vector<std::string> &fields) {
  if (fields.size() != 3) {
    return {"ERR ARG"};
  }
  const std::string &metric = fields[1];
  if (metric != "points" && metric != "minutes" &&
      metric != "assists" && metric != "eff") {
    return {"ERR METRIC"};
  }
  int k = 0;
  if (!parse_int(fields[2], 1, 100000, k)) {
    return {"ERR ARG"};
  }
  std::vector<int> ids = player_ids(state, false, "");
  std::vector<std::pair<int, int> > entries;
  for (std::size_t i = 0; i < ids.size(); ++i) {
    Totals totals = player_totals(state.players.at(ids[i]));
    int value = totals.points;
    if (metric == "minutes") {
      value = totals.minutes;
    } else if (metric == "assists") {
      value = totals.assists;
    } else if (metric == "eff") {
      value = totals.eff;
    }
    entries.push_back(std::make_pair(value, ids[i]));
  }
  std::sort(entries.begin(), entries.end(), rank_compare);
  int shown = k;
  if (shown > static_cast<int>(entries.size())) {
    shown = static_cast<int>(entries.size());
  }
  std::vector<std::string> lines;
  lines.push_back("RANK " + std::to_string(shown));
  for (int pos = 0; pos < shown; ++pos) {
    lines.push_back("R " + std::to_string(pos + 1) + " " +
                    std::to_string(entries[pos].second) + " " +
                    std::to_string(entries[pos].first));
  }
  return lines;
}
