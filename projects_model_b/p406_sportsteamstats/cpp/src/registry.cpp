#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Team& team) {
  if (teams_.find(team.teamId) != teams_.end()) return false;
  teams_.emplace(team.teamId, cloneTeam(team));
  return true;
}

Team* Registry::get(const string& teamId) {
  auto found = teams_.find(teamId);
  return found == teams_.end() ? nullptr : &found->second;
}

const Team* Registry::get(const string& teamId) const {
  auto found = teams_.find(teamId);
  return found == teams_.end() ? nullptr : &found->second;
}

vector<Team*> Registry::allTeams() {
  vector<Team*> result;
  for (auto& entry : teams_) result.push_back(&entry.second);
  return result;
}

vector<const Team*> Registry::allTeams() const {
  vector<const Team*> result;
  for (const auto& entry : teams_) result.push_back(&entry.second);
  return result;
}

size_t Registry::count() const {
  return teams_.size();
}

map<string, Team> Registry::snapshot() const {
  return teams_;
}

void Registry::restore(const map<string, Team>& saved) {
  teams_ = saved;
  recount();
}

i64 Registry::recount() {
  gamesTotal_ = 0;
  for (const auto& entry : teams_) {
    gamesTotal_ += static_cast<i64>(entry.second.games.size());
  }
  return gamesTotal_;
}

i64 Registry::totalGames() const {
  return gamesTotal_;
}
