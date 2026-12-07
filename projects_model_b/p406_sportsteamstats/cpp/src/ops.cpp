#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::registerTeam(const map<string, string>& pairs) {
  validateKeys(pairs, {"id", "name"});
  const string teamId = parseIdText(pairs.at("id"));
  const string name = parseNameText(pairs.at("name"));
  if (registry.get(teamId) != nullptr) throw CommandError(Status::Duplicate);
  auto before = registry.snapshot();
  registry.add(createTeam(teamId, name));
  journal.capture(before);
  return {"OK REGISTER id=" + teamId};
}

vector<string> OperationEngine::record(const map<string, string>& pairs) {
  validateKeys(pairs, {"team", "goals", "assists", "shots", "possession"});
  Team* team = requireTeam(pairs.at("team"));
  const i64 goals = parseInteger(pairs.at("goals"), 0, GOALS_MAX);
  const i64 assists = parseInteger(pairs.at("assists"), 0, ASSISTS_MAX);
  const i64 shots = parseInteger(pairs.at("shots"), 0, SHOTS_MAX);
  const i64 possession = parseInteger(pairs.at("possession"), 0, POSSESSION_MAX);
  if (goals > shots) throw CommandError(Status::Conflict);
  auto before = registry.snapshot();
  const i64 gid = team->nextGid;
  team->games.push_back(createGame(gid, goals, assists, shots, possession));
  team->nextGid += 1;
  registry.recount();
  journal.capture(before);
  return {"OK RECORD team=" + team->teamId + " game=" + to_string(gid)};
}

vector<string> OperationEngine::update(const map<string, string>& pairs) {
  validateKeys(pairs, {"team", "game", "field", "value"});
  Team* team = requireTeam(pairs.at("team"));
  Game* game = requireGame(*team, parseInteger(pairs.at("game"), 1, 1000000));
  const string& field = pairs.at("field");
  i64 low = 0;
  i64 high = 0;
  if (field == "goals") high = GOALS_MAX;
  else if (field == "assists") high = ASSISTS_MAX;
  else if (field == "shots") high = SHOTS_MAX;
  else if (field == "possession") high = POSSESSION_MAX;
  else throw CommandError(Status::Arg);
  const i64 value = parseInteger(pairs.at("value"), low, high);
  Game candidate = *game;
  if (field == "goals") candidate.goals = value;
  else if (field == "assists") candidate.assists = value;
  else if (field == "shots") candidate.shots = value;
  else candidate.possession = value;
  if (candidate.goals > candidate.shots) throw CommandError(Status::Conflict);
  auto before = registry.snapshot();
  if (field == "goals") game->goals = value;
  else if (field == "assists") game->assists = value;
  else if (field == "shots") game->shots = value;
  else game->possession = value;
  journal.capture(before);
  return {"OK UPDATE team=" + team->teamId + " game=" + to_string(game->gid) +
          " field=" + field};
}

vector<string> OperationEngine::remove(const map<string, string>& pairs) {
  validateKeys(pairs, {"team", "game"});
  Team* team = requireTeam(pairs.at("team"));
  const i64 gid = parseInteger(pairs.at("game"), 1, 1000000);
  Game* game = requireGame(*team, gid);
  const size_t index = static_cast<size_t>(game - team->games.data());
  auto before = registry.snapshot();
  team->games.erase(team->games.begin() + static_cast<ptrdiff_t>(index));
  registry.recount();
  journal.capture(before);
  return {"OK REMOVE team=" + team->teamId + " game=" + to_string(gid)};
}

vector<string> OperationEngine::rollback(const map<string, string>& pairs) {
  validateKeys(pairs, {"steps"});
  const i64 steps = parseInteger(pairs.at("steps"), 1, 1000000);
  if (!journal.canRollback(steps)) throw CommandError(Status::Empty);
  auto saved = journal.unwind(steps);
  registry.restore(saved);
  return {"OK ROLLBACK steps=" + to_string(steps) + " teams=" +
          to_string(registry.count())};
}

Team* OperationEngine::requireTeam(const string& raw) {
  const string teamId = parseIdText(raw);
  Team* team = registry.get(teamId);
  if (team == nullptr) throw CommandError(Status::NotFound);
  return team;
}

Game* OperationEngine::requireGame(Team& team, i64 gid) {
  for (Game& game : team.games) {
    if (game.gid == gid) return &game;
  }
  throw CommandError(Status::NotFound);
}
