#include "app.hpp"

std::vector<std::string> cmd_show(const Store &state,
                                  const std::vector<std::string> &fields) {
  if (fields.size() != 2) {
    return {"ERR ARG"};
  }
  int pid = 0;
  if (!parse_int(fields[1], 1, 999999, pid)) {
    return {"ERR ARG"};
  }
  std::map<int, Player>::const_iterator it = state.players.find(pid);
  if (it == state.players.end()) {
    return {"ERR NO_ID"};
  }
  const Player &player = it->second;
  std::vector<std::string> lines;
  lines.push_back("PLAYER " + std::to_string(pid) + " " + player.name + " " +
                  player.team + " " + player.role);
  std::map<int, Record>::const_iterator rec = player.recs.begin();
  while (rec != player.recs.end()) {
    const Record &entry = rec->second;
    lines.push_back("REC " + std::to_string(entry.match) + " " +
                    std::to_string(entry.points) + " " +
                    std::to_string(entry.minutes) + " " +
                    std::to_string(entry.assists));
    ++rec;
  }
  return lines;
}

std::vector<std::string> cmd_list(const Store &state,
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
  std::vector<std::string> lines;
  lines.push_back("LIST " + std::to_string(ids.size()));
  for (std::size_t i = 0; i < ids.size(); ++i) {
    const Player &player = state.players.at(ids[i]);
    lines.push_back("P " + std::to_string(ids[i]) + " " + player.name + " " +
                    player.team + " " + player.role);
  }
  return lines;
}
