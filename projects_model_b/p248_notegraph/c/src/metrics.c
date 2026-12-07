#include "common.h"

typedef struct {
  const Node *node;
  int64_t score;
  int incoming;
  int outgoing;
} Ranked;

static int met_compare_int(const void *left, const void *right) {
  int a = *(const int *)left;
  int b = *(const int *)right;
  return (a > b) - (a < b);
}

static bool met_rank_before(const Ranked *left, const Ranked *right) {
  if (left->score != right->score) {
    return left->score > right->score;
  }
  return strcmp(left->node->id, right->node->id) < 0;
}

StatusCode met_report(const Registry *registry, const LexedLine *line) {
  static const char *const ALLOWED[] = {"limit", NULL};
  StatusCode status = lex_require_args(line, ALLOWED, (const char *[]){NULL});
  if (status != ST_OK) {
    return status;
  }
  int limit = lex_read_int(line, "limit", true, 3, 1, 10, &status);
  if (status != ST_OK) {
    return status;
  }
  int weights[NG_MAX_NODES];
  Ranked ranked[NG_MAX_NODES];
  int count = registry->node_count;
  int64_t total = 0;
  for (int index = 0; index < count; index++) {
    const Node *node = &registry->nodes[index];
    weights[index] = node->weight;
    total += node->weight;
    ranked[index].node = node;
    ranked[index].score = reg_influence(registry, node);
    Incident counts = reg_incident(registry, node->id);
    ranked[index].incoming = counts.incoming;
    ranked[index].outgoing = counts.outgoing;
  }
  qsort(weights, (size_t)count, sizeof(int), met_compare_int);
  int outliers = 0;
  for (int index = 0; index < count; index++) {
    if (weights[index] > 80) {
      outliers++;
    }
  }
  int median = count == 0 ? 0 : weights[(count - 1) / 2];
  int p90 = 0;
  if (count > 0) {
    int index = (9 * count + 9) / 10 - 1;
    p90 = weights[index < 0 ? 0 : index];
  }
  int64_t mean = count == 0 ? 0 : total / count;
  printf("STATS nodes=%d edges=%d weight_sum=%" PRId64
         " weight_mean=%" PRId64 " weight_median=%d weight_p90=%d outliers=%d\n",
         count, registry->edge_count, total, mean, median, p90, outliers);
  for (int index = 1; index < count; index++) {
    Ranked moving = ranked[index];
    int slot = index - 1;
    while (slot >= 0 && met_rank_before(&moving, &ranked[slot])) {
      ranked[slot + 1] = ranked[slot];
      slot--;
    }
    ranked[slot + 1] = moving;
  }
  int shown = count < limit ? count : limit;
  for (int index = 0; index < shown; index++) {
    printf("RANK rank=%d id=%s score=%" PRId64 " in=%d out=%d\n",
           index + 1, ranked[index].node->id, ranked[index].score,
           ranked[index].incoming, ranked[index].outgoing);
  }
  return ST_OK;
}
