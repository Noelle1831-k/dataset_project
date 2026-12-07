#include "common.h"

void dom_team_init(Team *team, const char *id, const char *name) {
  memset(team, 0, sizeof(*team));
  snprintf(team->id, sizeof(team->id), "%s", id);
  snprintf(team->name, sizeof(team->name), "%s", name);
  team->next_gid = 1;
}

void dom_team_free(Team *team) {
  free(team->games);
  team->games = NULL;
  team->game_count = 0;
  team->game_cap = 0;
}

bool dom_team_clone(const Team *source, Team *target) {
  dom_team_init(target, source->id, source->name);
  target->next_gid = source->next_gid;
  if (source->game_count == 0) return true;
  target->games = (Game *)malloc(source->game_count * sizeof(Game));
  if (target->games == NULL) return false;
  memcpy(target->games, source->games, source->game_count * sizeof(Game));
  target->game_count = source->game_count;
  target->game_cap = source->game_count;
  return true;
}

bool dom_team_add_game(Team *team, int64_t gid, int64_t goals, int64_t assists,
                       int64_t shots, int64_t possession) {
  if (team->game_count == team->game_cap) {
    size_t next_cap = team->game_cap == 0 ? 4 : team->game_cap * 2;
    Game *grown = (Game *)realloc(team->games, next_cap * sizeof(Game));
    if (grown == NULL) return false;
    team->games = grown;
    team->game_cap = next_cap;
  }
  Game *game = &team->games[team->game_count];
  game->gid = gid;
  game->goals = goals;
  game->assists = assists;
  game->shots = shots;
  game->possession = possession;
  team->game_count += 1;
  return true;
}

Game *dom_find_game(Team *team, int64_t gid) {
  for (size_t index = 0; index < team->game_count; index += 1) {
    if (team->games[index].gid == gid) return &team->games[index];
  }
  return NULL;
}

bool dom_remove_game(Team *team, Game *game) {
  size_t index = (size_t)(game - team->games);
  if (index >= team->game_count) return false;
  if (index + 1 < team->game_count) {
    memmove(&team->games[index], &team->games[index + 1],
            (team->game_count - index - 1) * sizeof(Game));
  }
  team->game_count -= 1;
  return true;
}

int64_t dom_accuracy(int64_t goals, int64_t shots) {
  if (shots <= 0) return 0;
  int64_t value = 10000 * goals / shots;
  return value > 10000 ? 10000 : value;
}

int64_t dom_score_values(int64_t goals, int64_t assists, int64_t shots,
                         int64_t possession) {
  int64_t total = possession * 55 + dom_accuracy(goals, shots) * 2 / 5;
  total += goals * 300 + assists * 200 + shots / 5;
  return total > SCORE_CAP ? SCORE_CAP : total;
}

static int64_t dom_min(int64_t left, int64_t right) {
  return left < right ? left : right;
}

int64_t dom_score_totals(const Team *team, const Totals *totals) {
  const int64_t count = (int64_t)team->game_count;
  if (count == 0) return 0;
  const int64_t goals_avg = 100 * totals->goals / count;
  const int64_t assists_avg = 100 * totals->assists / count;
  const int64_t shots_avg = 100 * totals->shots / count;
  const int64_t possession_avg = totals->possession / count;
  int64_t total = possession_avg * 55 + dom_accuracy(totals->goals, totals->shots) * 2 / 5;
  total += goals_avg * 3 + assists_avg * 2 + shots_avg / 5;
  return dom_min(SCORE_CAP, total);
}

const char *dom_grade(int64_t score) {
  if (score >= 7000) return "ELITE";
  if (score >= 5000) return "STRONG";
  if (score >= 3000) return "SOLID";
  if (score >= 1500) return "DEVELOPING";
  return "WEAK";
}

Totals dom_totals(const Team *team) {
  Totals totals = {0, 0, 0, 0};
  for (size_t index = 0; index < team->game_count; index += 1) {
    totals.goals += team->games[index].goals;
    totals.assists += team->games[index].assists;
    totals.shots += team->games[index].shots;
    totals.possession += team->games[index].possession;
  }
  return totals;
}

const char *dom_insight(const Team *team, int64_t accuracy, int64_t possession_avg,
                        int64_t goals_avg) {
  if (team->game_count == 0) return "NO_SHOTS";
  int64_t shots = 0;
  for (size_t index = 0; index < team->game_count; index += 1) {
    shots += team->games[index].shots;
  }
  if (shots == 0) return "NO_SHOTS";
  if (accuracy < 3500 && 100 * shots / (int64_t)team->game_count >= 500) {
    return "FINISHING";
  }
  if (possession_avg < 50) return "POSSESSION";
  if (goals_avg < 100) return "ATTACK";
  return "BALANCED";
}

const char *dom_trend(const Team *team) {
  if (team->game_count <= 1) return "FLAT";
  int64_t earlier = 0;
  for (size_t index = 0; index + 1 < team->game_count; index += 1) {
    const Game *game = &team->games[index];
    earlier += dom_score_values(game->goals, game->assists, game->shots,
                                game->possession);
  }
  const int64_t previous_mean = earlier / (int64_t)(team->game_count - 1);
  const Game *latest = &team->games[team->game_count - 1];
  const int64_t latest_score = dom_score_values(latest->goals, latest->assists,
                                                latest->shots, latest->possession);
  if (latest_score > previous_mean) return "UP";
  if (latest_score < previous_mean) return "DOWN";
  return "FLAT";
}
