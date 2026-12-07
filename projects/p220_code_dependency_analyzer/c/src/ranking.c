#include "app.h"

static int compare_pairs(const void *left, const void *right) {
  const ScorePair *a = (const ScorePair *)left;
  const ScorePair *b = (const ScorePair *)right;
  if (a->score != b->score) {
    return b->score - a->score;
  }
  if (a->id < b->id) {
    return -1;
  }
  if (a->id > b->id) {
    return 1;
  }
  return 0;
}

int impact_scores(const Store *store, const char *kind, ScorePair *out) {
  int ids[MAX_NODES];
  int count;
  if (kind == NULL) {
    count = store_all_ids(store, ids);
  } else {
    count = ids_of_kind(store, kind, ids);
  }
  for (int index = 0; index < count; index += 1) {
    int reachable[MAX_NODES];
    int reached = reverse_reach(store, ids[index], reachable);
    out[index].id = ids[index];
    out[index].score = reached;
  }
  return count;
}

int rank_nodes(const Store *store, int k, const char *kind, ScorePair *out) {
  ScorePair scores[MAX_NODES];
  int total = impact_scores(store, kind, scores);
  qsort(scores, (size_t)total, sizeof(ScorePair), compare_pairs);
  int selected = 0;
  while (selected < total && selected < k) {
    out[selected] = scores[selected];
    selected += 1;
  }
  return selected;
}
