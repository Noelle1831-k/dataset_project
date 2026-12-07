#include "common.hpp"

using namespace std;
using namespace engine;

TeamStats engine::aggregateStats(const Team& team) {
  TeamStats data;
  data.id = team.teamId;
  data.name = team.name;
  data.games = static_cast<i64>(team.games.size());
  Totals totals = totalsFor(team.games);
  data.goals = totals.goals;
  data.assists = totals.assists;
  data.shots = totals.shots;
  data.accuracy = accuracyBp(totals.goals, totals.shots);
  if (data.games > 0) {
    data.possessionAvg = totals.possession / data.games;
    data.goalsAvg = 100 * totals.goals / data.games;
    data.assistsAvg = 100 * totals.assists / data.games;
    data.shotsAvg = 100 * totals.shots / data.games;
  }
  data.score = scoreTotals(team.games, totals.goals, totals.assists,
                           totals.shots, totals.possession);
  data.grade = gradeFor(data.score);
  data.trend = trendFor(team.games);
  data.insight = insightFor(team.games, data.accuracy, data.possessionAvg,
                            data.goalsAvg);
  data.value = data.score;
  return data;
}

string engine::renderTeam(const TeamStats& data) {
  return "TEAM id=" + data.id + " name=" + data.name +
         " games=" + to_string(data.games) + " goals=" + to_string(data.goals) +
         " assists=" + to_string(data.assists) + " shots=" + to_string(data.shots) +
         " possession_avg=" + to_string(data.possessionAvg) +
         " goals_avg=" + to_string(data.goalsAvg) +
         " assists_avg=" + to_string(data.assistsAvg) +
         " shots_avg=" + to_string(data.shotsAvg) +
         " accuracy_bp=" + to_string(data.accuracy) +
         " score=" + to_string(data.score) + " grade=" + data.grade +
         " trend=" + data.trend + " insight=" + data.insight;
}

vector<string> engine::renderAll(const Registry& registry) {
  const auto teams = registry.allTeams();
  vector<string> lines{"REPORT teams=" + to_string(teams.size())};
  for (const Team* team : teams) {
    TeamStats data = aggregateStats(*team);
    lines.push_back("TEAM id=" + data.id + " name=" + data.name +
                    " games=" + to_string(data.games) + " score=" +
                    to_string(data.score) + " grade=" + data.grade);
  }
  return lines;
}

vector<string> engine::renderRank(const string& metric,
                                  const vector<TeamStats>& rows) {
  vector<string> lines{"RANK metric=" + metric + " count=" + to_string(rows.size())};
  i64 index = 1;
  for (const TeamStats& row : rows) {
    lines.push_back("RANK rank=" + to_string(index) + " team=" + row.id +
                    " value=" + to_string(row.value) + " score=" +
                    to_string(row.score) + " games=" + to_string(row.games) +
                    " grade=" + row.grade);
    index += 1;
  }
  return lines;
}
