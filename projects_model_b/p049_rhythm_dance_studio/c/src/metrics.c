#include "common.h"

static int64_t met_nearest_rank(const int64_t *sorted, int size, int64_t pct) {
  int64_t index;
  int64_t span = (int64_t)size;
  if (size == 0) {
    return 0;
  }
  index = (pct * span + 99) / 100 - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= span) {
    index = span - 1;
  }
  return sorted[index];
}

static int met_cmp_int(const void *left, const void *right) {
  int64_t a = *(const int64_t *)left;
  int64_t b = *(const int64_t *)right;
  if (a < b) {
    return -1;
  }
  return a > b ? 1 : 0;
}

void met_analyze(const DomClass *items, int count, MetStats *out) {
  int64_t fees[MAX_CLASSES];
  int64_t total_fee = 0;
  int64_t limit;
  int i;
  memset(out, 0, sizeof *out);
  out->n = (int64_t)count;
  if (count == 0) {
    return;
  }
  for (i = 0; i < count; ++i) {
    fees[i] = items[i].fee;
    total_fee += items[i].fee;
    out->enrolled += items[i].enrolled;
    out->score_total += dom_score(&items[i]);
    if (strcmp(dom_status(&items[i]), "HOT") == 0) {
      out->hot += 1;
    }
  }
  qsort(fees, (size_t)count, sizeof(int64_t), met_cmp_int);
  out->mean_fee = total_fee / out->n;
  out->median_fee = fees[(count - 1) / 2];
  out->p95_fee = met_nearest_rank(fees, count, 95);
  limit = 2 * out->mean_fee;
  for (i = 0; i < count; ++i) {
    if (fees[i] > limit) {
      out->outliers += 1;
    }
  }
}

void met_format_class(const DomClass *item, char *buf, size_t len) {
  snprintf(buf, len,
           "CLASS id=%s style=%s level=%" PRId64 " fee=%" PRId64
           " enrolled=%" PRId64 " rating=%" PRId64 " score=%" PRId64 " status=%s",
           item->id, item->style, item->level, item->fee,
           item->enrolled, item->rating, dom_score(item), dom_status(item));
}

void met_format_rank(int pos, const DomClass *item, char *buf, size_t len) {
  snprintf(buf, len, "RANK pos=%d id=%s score=%" PRId64, pos, item->id, dom_score(item));
}

void met_format_report(const MetStats *stats, char *buf, size_t len) {
  snprintf(buf, len,
           "OK REPORT n=%" PRId64 " enrolled=%" PRId64 " mean_fee=%" PRId64
           " median_fee=%" PRId64 " p95_fee=%" PRId64 " outliers=%" PRId64
           " score_total=%" PRId64 " hot=%" PRId64,
           stats->n, stats->enrolled, stats->mean_fee, stats->median_fee,
           stats->p95_fee, stats->outliers, stats->score_total, stats->hot);
}
