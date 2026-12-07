#include "common.h"

static int srch_compare(const void *left, const void *right) {
  const TeamStats *a = (const TeamStats *)left;
  const TeamStats *b = (const TeamStats *)right;
  if (a->value != b->value) return a->value > b->value ? -1 : 1;
  if (a->score != b->score) return a->score > b->score ? -1 : 1;
  return strcmp(a->id, b->id);
}

size_t srch_rank(const Registry *registry, const char *metric, int64_t top,
                 int64_t min_games, int64_t min_possession, TeamStats *rows,
                 size_t capacity) {
  size_t count = 0;
  for (size_t index = 0; index < registry->team_count; index += 1) {
    TeamStats stats;
    met_aggregate(&registry->teams[index], &stats);
    if (stats.games < min_games) continue;
    if (stats.possession_avg < min_possession) continue;
    if (strcmp(metric, "goals") == 0) stats.value = stats.goals;
    else if (strcmp(metric, "assists") == 0) stats.value = stats.assists;
    else if (strcmp(metric, "shots") == 0) stats.value = stats.shots;
    else if (strcmp(metric, "possession") == 0) stats.value = stats.possession_avg;
    else if (strcmp(metric, "accuracy") == 0) stats.value = stats.accuracy;
    else stats.value = stats.score;
    if (count < capacity) rows[count++] = stats;
  }
  if (count > 1) qsort(rows, count, sizeof(TeamStats), srch_compare);
  if ((int64_t)count > top) count = (size_t)top;
  return count;
}
