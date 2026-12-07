#include "app.hpp"

Store new_store() {
  Store state;
  return state;
}

Player *find_player(Store &state, int pid) {
  std::map<int, Player>::iterator it = state.players.find(pid);
  if (it == state.players.end()) {
    return NULL;
  }
  return &it->second;
}

std::string add_error(Store &state, int pid) {
  if (state.players.find(pid) != state.players.end()) {
    return "ERR DUP_ID";
  }
  if (state.players.size() >= static_cast<std::size_t>(MAX_PLAYERS)) {
    return "ERR CAPACITY";
  }
  return "";
}

void add_player(Store &state, int pid, const std::string &name,
                const std::string &team, const std::string &role) {
  Player player;
  player.id = pid;
  player.name = name;
  player.team = team;
  player.role = role;
  state.players[pid] = player;
}

bool remove_player(Store &state, int pid) {
  std::map<int, Player>::iterator it = state.players.find(pid);
  if (it == state.players.end()) {
    return false;
  }
  state.players.erase(it);
  return true;
}

std::string record_error(Store &state, int pid, int mid) {
  Player *player = find_player(state, pid);
  if (player == NULL) {
    return "ERR NO_ID";
  }
  if (player->recs.find(mid) == player->recs.end()) {
    if (player->recs.size() >= static_cast<std::size_t>(MAX_RECORDS)) {
      return "ERR CAPACITY";
    }
  }
  return "";
}

void put_record(Store &state, int pid, int mid, int points, int minutes, int assists) {
  Record rec;
  rec.match = mid;
  rec.points = points;
  rec.minutes = minutes;
  rec.assists = assists;
  state.players[pid].recs[mid] = rec;
}

std::vector<int> player_ids(const Store &state, bool filtered, const std::string &team) {
  std::vector<int> ids;
  std::map<int, Player>::const_iterator it = state.players.begin();
  while (it != state.players.end()) {
    if (!filtered || it->second.team == team) {
      ids.push_back(it->first);
    }
    ++it;
  }
  return ids;
}
