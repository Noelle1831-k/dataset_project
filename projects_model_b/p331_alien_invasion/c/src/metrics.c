#include "common.h"

static int met_cmp(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  return (a > b) - (a < b);
}

void met_report(State *state) {
  int active = 0;
  int64_t values[MAX_CONTACTS];
  Alien *top = NULL;
  for (int i = 0; i < state->registry.count; i++) {
    Alien *alien = &state->registry.items[i];
    if (strcmp(alien->status, "active") != 0) continue;
    values[active++] = alien->power;
    if (!top || alien->power > top->power || (alien->power == top->power && alien->id < top->id))
      top = alien;
  }
  qsort(values, (size_t)active, sizeof(int64_t), met_cmp);
  int64_t total = 0;
  for (int i = 0; i < active; i++) total += values[i];
  int64_t mean_bp = active ? (total * 10000) / active : 0;
  int64_t median = 0, p90 = 0;
  if (active) {
    int middle = active / 2;
    median = active % 2 ? values[middle] : (values[middle - 1] + values[middle]) / 2;
    p90 = values[(active - 1) * 90 / 100];
  }
  printf("REPORT base=%s difficulty=%d revision=%d\n", state->base, state->difficulty,
    state->revision);
  printf("COUNTS total=%d active=%d down=%d\n", state->registry.count, active,
    state->registry.count - active);
  printf("SCORE total=%" PRId64 "\n", state->score);
  printf("POWER total=%" PRId64 " mean_bp=%" PRId64 " max=%" PRId64
    " median=%" PRId64 " p90=%" PRId64 "\n", total, mean_bp,
    active ? values[active - 1] : 0, median, p90);
  printf("THREAT=%s\n", dom_threat(total));
  int counts[26];
  reg_sector_counts(&state->registry, counts);
  printf("SECTOR");
  bool any = false;
  for (int i = 0; i < 26; i++) if (counts[i]) { printf(" %c=%d", 'A' + i, counts[i]); any = true; }
  printf("%s\n", any ? "" : " none");
  if (top) printf("TOP id=%d power=%" PRId64 " type=%s\n", top->id, top->power, top->type);
  else printf("TOP none\n");
}
