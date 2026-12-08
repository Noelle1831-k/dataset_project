#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
  const int64_t a = *(const int64_t *)left;
  const int64_t b = *(const int64_t *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

Stats met_summarize(const int64_t *damages, int count) {
  Stats stats;
  memset(&stats, 0, sizeof(stats));
  if (count <= 0) {
    return stats;
  }
  int64_t sorted[JOURNAL_CAP];
  memcpy(sorted, damages, (size_t)count * sizeof(int64_t));
  qsort(sorted, (size_t)count, sizeof(int64_t), met_compare_i64);
  int64_t total = 0;
  for (int i = 0; i < count; i++) {
    total += sorted[i];
  }
  stats.count = (int64_t)count;
  stats.total = total;
  stats.mean = total / count;
  stats.median = sorted[(count - 1) / 2];
  stats.p90 = sorted[(9 * (count - 1)) / 10];
  stats.max_value = sorted[count - 1];
  return stats;
}

void met_render_report(const Registry *registry, const Journal *journal, char *out, size_t cap) {
  const Stats stats = met_summarize(journal->damages, journal->count);
  snprintf(out, cap,
           "OK REPORT heroes=%d villains=%d strikes=%" PRId64 " damage=%" PRId64
           " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " defeated=%d",
           reg_hero_count(registry), reg_villain_count(registry), stats.count, stats.total,
           stats.mean, stats.median, stats.p90, reg_defeated_count(registry));
}

void met_render_villain(const Villain *villain, char *out, size_t cap) {
  snprintf(out, cap,
           "OK REPORT vid=%s hp=%" PRId64 " armor=%" PRId64 " threat=%" PRId64
           " strikes=%" PRId64 " damage=%" PRId64 " defeated=%d",
           villain->vid, villain->hp, villain->armor, villain->threat,
           villain->strikes, villain->total_damage,
           dom_villain_defeated(villain) ? 1 : 0);
}

int met_render_leaderboard(Hero *const *heroes, int count, char lines[][MAX_LINE_LEN], int capacity) {
  if (capacity < 1) {
    return 0;
  }
  int used = 0;
  snprintf(lines[used], MAX_LINE_LEN, "OK LEADERBOARD n=%d", count);
  used++;
  for (int i = 0; i < count && used < capacity; i++) {
    const Hero *hero = heroes[i];
    snprintf(lines[used], MAX_LINE_LEN,
             "RANK rank=%d hid=%s name=%s damage=%" PRId64 " strikes=%" PRId64 " energy=%" PRId64,
             i + 1, hero->hid, hero->name, hero->total_damage, hero->strikes, hero->energy);
    used++;
  }
  return used;
}
