#include "common.hpp"

using namespace std;
using namespace engine;

Game engine::createGame(i64 gid, i64 goals, i64 assists, i64 shots, i64 possession) {
  if (goals > shots) throw CommandError(Status::Conflict);
  return Game{gid, goals, assists, shots, possession};
}

Team engine::createTeam(const string& teamId, const string& name) {
  return Team{teamId, name, 1, {}};
}

Team engine::cloneTeam(const Team& source) {
  Team copy = source;
  return copy;
}

i64 engine::accuracyBp(i64 goals, i64 shots) {
  if (shots <= 0) return 0;
  return min<i64>(10000, 10000 * goals / shots);
}

i64 engine::scoreValues(i64 goals, i64 assists, i64 shots, i64 possession) {
  i64 total = possession * 55 + accuracyBp(goals, shots) * 2 / 5;
  total += goals * 300 + assists * 200 + shots / 5;
  return min<i64>(SCORE_CAP, total);
}

i64 engine::scoreTotals(const vector<Game>& games, i64 goals, i64 assists,
                        i64 shots, i64 possession) {
  const i64 count = static_cast<i64>(games.size());
  if (count == 0) return 0;
  const i64 goalsAvg = 100 * goals / count;
  const i64 assistsAvg = 100 * assists / count;
  const i64 shotsAvg = 100 * shots / count;
  const i64 possessionAvg = possession / count;
  i64 total = possessionAvg * 55 + accuracyBp(goals, shots) * 2 / 5;
  total += goalsAvg * 3 + assistsAvg * 2 + shotsAvg / 5;
  return min<i64>(SCORE_CAP, total);
}

string engine::gradeFor(i64 score) {
  if (score >= 7000) return "ELITE";
  if (score >= 5000) return "STRONG";
  if (score >= 3000) return "SOLID";
  if (score >= 1500) return "DEVELOPING";
  return "WEAK";
}

Totals engine::totalsFor(const vector<Game>& games) {
  Totals totals{0, 0, 0, 0};
  for (const Game& game : games) {
    totals.goals += game.goals;
    totals.assists += game.assists;
    totals.shots += game.shots;
    totals.possession += game.possession;
  }
  return totals;
}

string engine::insightFor(const vector<Game>& games, i64 accuracy,
                          i64 possessionAvg, i64 goalsAvg) {
  if (games.empty()) return "NO_SHOTS";
  i64 shots = 0;
  for (const Game& game : games) shots += game.shots;
  if (shots == 0) return "NO_SHOTS";
  if (accuracy < 3500 && 100 * shots / static_cast<i64>(games.size()) >= 500) {
    return "FINISHING";
  }
  if (possessionAvg < 50) return "POSSESSION";
  if (goalsAvg < 100) return "ATTACK";
  return "BALANCED";
}

string engine::trendFor(const vector<Game>& games) {
  if (games.size() <= 1) return "FLAT";
  i64 earlier = 0;
  for (size_t index = 0; index + 1 < games.size(); index += 1) {
    const Game& game = games[index];
    earlier += scoreValues(game.goals, game.assists, game.shots, game.possession);
  }
  const i64 previousMean = earlier / static_cast<i64>(games.size() - 1);
  const Game& latestGame = games.back();
  const i64 latest = scoreValues(latestGame.goals, latestGame.assists,
                                 latestGame.shots, latestGame.possession);
  if (latest > previousMean) return "UP";
  if (latest < previousMean) return "DOWN";
  return "FLAT";
}
