#include "common.h"

static int cmp_int64(const void *a, const void *b) {
  int64_t left = *(const int64_t *)a;
  int64_t right = *(const int64_t *)b;
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

void met_format_state(const Kingdom *realm, char *out, size_t cap) {
  snprintf(out, cap,
           "turn=%" PRId64 " gold=%" PRId64 " food=%" PRId64 " wood=%" PRId64
           " stone=%" PRId64 " pop=%" PRId64 " army=%" PRId64 " defense=%" PRId64
           " structures=%d score=%" PRId64,
           realm->turn, realm->gold, realm->food, realm->wood, realm->stone, realm->pop,
           realm->army, dom_defense(realm), realm->nstruct, dom_score(realm));
}

Summary met_summarize(const Structure *items, int count) {
  Summary summary;
  int64_t scores[MAX_STRUCTURES];
  int64_t level_total = 0;
  int64_t total = 0;
  int index = 0;
  int middle = 0;
  memset(&summary, 0, sizeof(summary));
  if (count <= 0) {
    return summary;
  }
  for (index = 0; index < count; ++index) {
    scores[index] = SCORE_PER_LEVEL[items[index].kind] * items[index].level;
    level_total += items[index].level;
    total += scores[index];
  }
  qsort(scores, (size_t)count, sizeof(int64_t), cmp_int64);
  middle = count / 2;
  if (count % 2 == 1) {
    summary.median_score = scores[middle];
  } else {
    summary.median_score = (scores[middle - 1] + scores[middle]) / 2;
  }
  summary.matched = (int64_t)count;
  summary.total_score = total;
  summary.mean_level_x10 = level_total * 10 / (int64_t)count;
  summary.max_score = scores[count - 1];
  return summary;
}

void met_format_header(const Summary *summary, int shown, char *out, size_t cap) {
  snprintf(out, cap,
           "REPORT ok=1 matched=%" PRId64 " shown=%d total_score=%" PRId64
           " mean_level_x10=%" PRId64 " median_score=%" PRId64 " max_score=%" PRId64,
           summary->matched, shown, summary->total_score, summary->mean_level_x10,
           summary->median_score, summary->max_score);
}

void met_format_row(const Structure *item, char *out, size_t cap) {
  snprintf(out, cap, "ROW id=%" PRId64 " type=%s level=%" PRId64 " score=%" PRId64,
           item->sid, dom_kind_name(item->kind), item->level,
           SCORE_PER_LEVEL[item->kind] * item->level);
}
