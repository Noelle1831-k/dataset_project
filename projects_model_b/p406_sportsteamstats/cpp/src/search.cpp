#include "common.hpp"

using namespace std;
using namespace engine;

vector<TeamStats> engine::rankTeams(const Registry& registry, const string& metric,
                                    i64 top, i64 minGames, i64 minPossession) {
  vector<TeamStats> rows;
  for (const Team* team : registry.allTeams()) {
    TeamStats data = aggregateStats(*team);
    if (data.games < minGames) continue;
    if (data.possessionAvg < minPossession) continue;
    if (metric == "goals") data.value = data.goals;
    else if (metric == "assists") data.value = data.assists;
    else if (metric == "shots") data.value = data.shots;
    else if (metric == "possession") data.value = data.possessionAvg;
    else if (metric == "accuracy") data.value = data.accuracy;
    else data.value = data.score;
    rows.push_back(data);
  }
  sort(rows.begin(), rows.end(), [](const TeamStats& left, const TeamStats& right) {
    if (left.value != right.value) return left.value > right.value;
    if (left.score != right.score) return left.score > right.score;
    return left.id < right.id;
  });
  const size_t limit = min<size_t>(static_cast<size_t>(top), rows.size());
  rows.resize(limit);
  return rows;
}
