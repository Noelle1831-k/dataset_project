#include "common.h"

static int compare_id(const Match *left, const Match *right) {
  int order = strcmp(left->id, right->id);
  return order < 0 ? -1 : order > 0 ? 1 : 0;
}

int64_t srch_top_edge(const Match *match) {
  int64_t values[3];
  dom_edges(match, values);
  int64_t best = values[0];
  if (values[1] > best) best = values[1];
  if (values[2] > best) best = values[2];
  return best;
}

int64_t srch_top_probability(const Match *match) {
  int64_t values[3];
  dom_probabilities(match, values);
  int64_t best = values[0];
  if (values[1] > best) best = values[1];
  if (values[2] > best) best = values[2];
  return best;
}

static bool before(const Match *left, const Match *right, const char *mode) {
  if (strcmp(mode, "id") == 0) return compare_id(left, right) < 0;
  int64_t lvalue = strcmp(mode, "prob") == 0 ? srch_top_probability(left) : srch_top_edge(left);
  int64_t rvalue = strcmp(mode, "prob") == 0 ? srch_top_probability(right) : srch_top_edge(right);
  if (lvalue != rvalue) return lvalue > rvalue;
  return compare_id(left, right) < 0;
}

static void insertion_sort(Match *items, int count, const char *mode) {
  for (int i = 1; i < count; ++i) {
    Match key = items[i];
    int j = i - 1;
    while (j >= 0 && before(&key, &items[j], mode)) {
      items[j + 1] = items[j];
      --j;
    }
    items[j + 1] = key;
  }
}

int srch_filter(const Registry *registry, const OptText *league, const OptText *status,
                const char *sort_mode, int limit, Match *out) {
  Match values[MAX_MATCHES];
  int total = 0;
  reg_all(registry, values, &total);
  int selected = 0;
  for (int i = 0; i < total; ++i) {
    if (league->has && strcmp(values[i].league, league->value) != 0) continue;
    if (status->has && strcmp(values[i].status, status->value) != 0) continue;
    out[selected++] = values[i];
  }
  insertion_sort(out, selected, sort_mode);
  return selected < limit ? selected : limit;
}

static bool board_before(const Match *left, const Match *right) {
  int64_t ledge = srch_top_edge(left);
  int64_t redge = srch_top_edge(right);
  if (ledge != redge) return ledge > redge;
  int64_t lprob = srch_top_probability(left);
  int64_t rprob = srch_top_probability(right);
  if (lprob != rprob) return lprob > rprob;
  return compare_id(left, right) < 0;
}

int srch_leaderboard(const Registry *registry, const OptText *league, int k, Match *out) {
  Match values[MAX_MATCHES];
  int total = 0;
  reg_all(registry, values, &total);
  int selected = 0;
  for (int i = 0; i < total; ++i) {
    if (league->has && strcmp(values[i].league, league->value) != 0) continue;
    out[selected++] = values[i];
  }
  for (int i = 1; i < selected; ++i) {
    Match key = out[i];
    int j = i - 1;
    while (j >= 0 && board_before(&key, &out[j])) {
      out[j + 1] = out[j];
      --j;
    }
    out[j + 1] = key;
  }
  return selected < k ? selected : k;
}
