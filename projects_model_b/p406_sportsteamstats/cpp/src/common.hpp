#ifndef SPORTSTEAMSTATS_COMMON_HPP
#define SPORTSTEAMSTATS_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status {
  Ok,
  Syntax,
  BadType,
  Arg,
  Range,
  Duplicate,
  NotFound,
  Conflict,
  Empty,
  Unknown,
};

struct CommandError : std::exception {
  Status status;
  explicit CommandError(Status value) : status(value) {}
};

std::string statusName(Status status);

struct Game {
  i64 gid;
  i64 goals;
  i64 assists;
  i64 shots;
  i64 possession;
};

struct Team {
  std::string teamId;
  std::string name;
  i64 nextGid;
  std::vector<Game> games;
};

struct Totals {
  i64 goals;
  i64 assists;
  i64 shots;
  i64 possession;
};

constexpr i64 GOALS_MAX = 99;
constexpr i64 ASSISTS_MAX = 99;
constexpr i64 SHOTS_MAX = 999;
constexpr i64 POSSESSION_MAX = 100;
constexpr i64 SCORE_CAP = 10000;

Game createGame(i64 gid, i64 goals, i64 assists, i64 shots, i64 possession);
Team createTeam(const std::string& teamId, const std::string& name);
Team cloneTeam(const Team& source);
i64 accuracyBp(i64 goals, i64 shots);
i64 scoreValues(i64 goals, i64 assists, i64 shots, i64 possession);
i64 scoreTotals(const std::vector<Game>& games, i64 goals, i64 assists,
                i64 shots, i64 possession);
std::string gradeFor(i64 score);
Totals totalsFor(const std::vector<Game>& games);
std::string insightFor(const std::vector<Game>& games, i64 accuracy,
                       i64 possessionAvg, i64 goalsAvg);
std::string trendFor(const std::vector<Game>& games);

struct ParsedLine {
  bool empty;
  std::string command;
  std::vector<std::string> args;
};

ParsedLine splitCommand(const std::string& raw);
std::map<std::string, std::string> parsePairs(const std::vector<std::string>& tokens);
i64 parseInteger(const std::string& text, i64 low, i64 high);
void validateKeys(const std::map<std::string, std::string>& pairs,
                  const std::vector<std::string>& required,
                  const std::vector<std::string>& optional = {});
std::string parseIdText(const std::string& value);
std::string parseNameText(const std::string& value);

class Registry {
 public:
  bool add(const Team& team);
  Team* get(const std::string& teamId);
  const Team* get(const std::string& teamId) const;
  std::vector<Team*> allTeams();
  std::vector<const Team*> allTeams() const;
  std::size_t count() const;
  std::map<std::string, Team> snapshot() const;
  void restore(const std::map<std::string, Team>& saved);
  i64 recount();
  i64 totalGames() const;

 private:
  std::map<std::string, Team> teams_;
  i64 gamesTotal_ = 0;
};

class JournalLog {
 public:
  void capture(const std::map<std::string, Team>& snapshot);
  std::size_t depth() const;
  bool empty() const;
  bool canRollback(i64 steps) const;
  std::map<std::string, Team> unwind(i64 steps);

 private:
  std::deque<std::map<std::string, Team>> entries_;
};

class OperationEngine {
 public:
  Registry registry;
  JournalLog journal;

  std::vector<std::string> registerTeam(const std::map<std::string, std::string>& pairs);
  std::vector<std::string> record(const std::map<std::string, std::string>& pairs);
  std::vector<std::string> update(const std::map<std::string, std::string>& pairs);
  std::vector<std::string> remove(const std::map<std::string, std::string>& pairs);
  std::vector<std::string> rollback(const std::map<std::string, std::string>& pairs);

 private:
  Team* requireTeam(const std::string& raw);
  Game* requireGame(Team& team, i64 gid);
};

struct TeamStats {
  std::string id;
  std::string name;
  std::string grade;
  std::string trend;
  std::string insight;
  i64 games = 0;
  i64 goals = 0;
  i64 assists = 0;
  i64 shots = 0;
  i64 possessionAvg = 0;
  i64 goalsAvg = 0;
  i64 assistsAvg = 0;
  i64 shotsAvg = 0;
  i64 accuracy = 0;
  i64 score = 0;
  i64 value = 0;
};

TeamStats aggregateStats(const Team& team);
std::string renderTeam(const TeamStats& data);
std::vector<std::string> renderAll(const Registry& registry);
std::vector<std::string> renderRank(const std::string& metric,
                                    const std::vector<TeamStats>& rows);
std::vector<TeamStats> rankTeams(const Registry& registry, const std::string& metric,
                                 i64 top, i64 minGames, i64 minPossession);

}  // namespace engine

#endif
