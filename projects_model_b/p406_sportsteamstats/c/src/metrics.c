#include "common.h"

void met_aggregate(const Team *team, TeamStats *stats) {
  memset(stats, 0, sizeof(*stats));
  snprintf(stats->id, sizeof(stats->id), "%s", team->id);
  snprintf(stats->name, sizeof(stats->name), "%s", team->name);
  stats->games = (int64_t)team->game_count;
  Totals totals = dom_totals(team);
  stats->goals = totals.goals;
  stats->assists = totals.assists;
  stats->shots = totals.shots;
  stats->accuracy = dom_accuracy(totals.goals, totals.shots);
  if (stats->games > 0) {
    stats->possession_avg = totals.possession / stats->games;
    stats->goals_avg = 100 * totals.goals / stats->games;
    stats->assists_avg = 100 * totals.assists / stats->games;
    stats->shots_avg = 100 * totals.shots / stats->games;
  }
  stats->score = dom_score_totals(team, &totals);
  stats->grade = dom_grade(stats->score);
  stats->trend = dom_trend(team);
  stats->insight = dom_insight(team, stats->accuracy, stats->possession_avg,
                               stats->goals_avg);
  stats->value = stats->score;
}

void met_print_team(const TeamStats *stats) {
  printf("TEAM id=%s name=%s games=%" PRId64 " goals=%" PRId64
         " assists=%" PRId64 " shots=%" PRId64 " possession_avg=%" PRId64
         " goals_avg=%" PRId64 " assists_avg=%" PRId64 " shots_avg=%" PRId64
         " accuracy_bp=%" PRId64 " score=%" PRId64 " grade=%s trend=%s insight=%s\n",
         stats->id, stats->name, stats->games, stats->goals, stats->assists,
         stats->shots, stats->possession_avg, stats->goals_avg, stats->assists_avg,
         stats->shots_avg, stats->accuracy, stats->score, stats->grade,
         stats->trend, stats->insight);
}

void met_print_all(const Registry *registry) {
  printf("REPORT teams=%zu\n", reg_count(registry));
  for (size_t index = 0; index < registry->team_count; index += 1) {
    TeamStats stats;
    met_aggregate(&registry->teams[index], &stats);
    printf("TEAM id=%s name=%s games=%" PRId64 " score=%" PRId64
           " grade=%s\n", stats.id, stats.name, stats.games, stats.score, stats.grade);
  }
}

void met_print_rank(const char *metric, const TeamStats *rows, size_t count) {
  printf("RANK metric=%s count=%zu\n", metric, count);
  for (size_t index = 0; index < count; index += 1) {
    const TeamStats *row = &rows[index];
    printf("RANK rank=%zu team=%s value=%" PRId64 " score=%" PRId64
           " games=%" PRId64 " grade=%s\n", index + 1, row->id, row->value,
           row->score, row->games, row->grade);
  }
}
