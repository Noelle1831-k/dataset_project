#include "common.h"

static int score_cmp(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  if (a < b) return -1;
  if (a > b) return 1;
  return 0;
}

void met_compute(const Fighter *fighters, int count, Summary *summary) {
  int64_t scores[MAX_FIGHTERS];
  memset(summary, 0, sizeof(*summary));
  summary->count = count;
  for (int i = 0; i < count; ++i) {
    scores[i] = fighters[i].score;
    summary->total_score += fighters[i].score;
    if (fighters[i].status == 0) summary->active += 1;
  }
  summary->ko = count - summary->active;
  if (count > 0) summary->mean = summary->total_score / count;
  if (count > 0) {
    qsort(scores, (size_t)count, sizeof(int64_t), score_cmp);
    int middle = count / 2;
    if (count % 2 == 1) summary->median = scores[middle];
    else summary->median = (scores[middle - 1] + scores[middle]) / 2;
    summary->max_score = scores[count - 1];
  }
}

void met_summary_line(const Fighter *fighters, int count, char *out, size_t cap) {
  Summary summary;
  met_compute(fighters, count, &summary);
  snprintf(out, cap,
           "SUMMARY count=%d active=%d ko=%d total_score=%" PRId64
           " mean_score=%" PRId64 " median_score=%" PRId64
           " max_score=%" PRId64,
           count, summary.active, summary.ko, summary.total_score,
           summary.mean, summary.median, summary.max_score);
}
