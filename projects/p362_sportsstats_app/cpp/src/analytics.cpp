#include "app.hpp"

#include <algorithm>

std::vector<std::string> cmd_stats(const Store &state,
                                   const std::vector<std::string> &fields) {
  if (fields.size() > 2) {
    return {"ERR ARG"};
  }
  bool filtered = false;
  std::string team;
  if (fields.size() == 2) {
    if (!valid_ident(fields[1])) {
      return {"ERR ARG"};
    }
    filtered = true;
    team = fields[1];
  }
  std::vector<int> ids = player_ids(state, filtered, team);
  std::vector<int> points;
  int total_points = 0;
  int total_minutes = 0;
  int total_assists = 0;
  for (std::size_t i = 0; i < ids.size(); ++i) {
    const Player &player = state.players.at(ids[i]);
    std::map<int, Record>::const_iterator it = player.recs.begin();
    while (it != player.recs.end()) {
      const Record &rec = it->second;
      points.push_back(rec.points);
      total_points += rec.points;
      total_minutes += rec.minutes;
      total_assists += rec.assists;
      ++it;
    }
  }
  int records = static_cast<int>(points.size());
  int mean = 0;
  int median = 0;
  int high = 0;
  int low = 0;
  if (records > 0) {
    mean = total_points / records;
    std::sort(points.begin(), points.end());
    median = points[(records - 1) / 2];
    high = points[records - 1];
    low = points[0];
  }
  std::string line = "STATS " + std::to_string(ids.size()) + " " +
                     std::to_string(records) + " " + std::to_string(total_points) +
                     " " + std::to_string(total_minutes) + " " +
                     std::to_string(total_assists) + " " + std::to_string(mean) +
                     " " + std::to_string(median) + " " + std::to_string(high) +
                     " " + std::to_string(low);
  return {line};
}
