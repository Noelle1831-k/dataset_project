#include "common.h"

static void met_sort(int64_t *values, int count)
{
  for (int i = 1; i < count; i++) {
    int64_t key = values[i];
    int j = i - 1;
    while (j >= 0 && values[j] > key) {
      values[j + 1] = values[j];
      j--;
    }
    values[j + 1] = key;
  }
}

void met_calculate(const int64_t *values, int count, int64_t target, Stats *out)
{
  memset(out, 0, sizeof(*out));
  out->count = count;
  if (count == 0) {
    return;
  }
  int64_t ordered[MAX_ENTRIES];
  for (int i = 0; i < count; i++) {
    ordered[i] = values[i];
    out->sum += values[i];
  }
  met_sort(ordered, count);
  out->minimum = ordered[0];
  out->maximum = ordered[count - 1];
  out->mean = dom_floor_div(out->sum, out->count);
  if (count % 2 == 1) {
    out->median = ordered[count / 2];
  } else {
    out->median = dom_floor_div(ordered[count / 2 - 1] + ordered[count / 2], 2);
  }
  out->p25 = ordered[(int)((out->count - 1) * 25 / 100)];
  out->p75 = ordered[(int)((out->count - 1) * 75 / 100)];
  int64_t iqr = out->p75 - out->p25;
  int64_t low_fence = out->p25 - 2 * iqr;
  int64_t high_fence = out->p75 + 2 * iqr;
  for (int i = 0; i < count; i++) {
    if (ordered[i] < low_fence || ordered[i] > high_fence) {
      out->outliers++;
    }
    if (ordered[i] == target) {
      out->matched++;
    }
  }
}

void met_format_entry(const Entry *entry, char *buffer, size_t size)
{
  snprintf(buffer, size, "ENTRY id=%" PRId64 " value=%" PRId64, entry->ident, entry->value);
}

void met_format_filter(int64_t count, int64_t sum, int64_t top, char *buffer, size_t size)
{
  snprintf(buffer, size, "OK FILTER count=%" PRId64 " sum=%" PRId64 " top=%" PRId64,
           count, sum, top);
}

void met_format_report(const Stats *stats, int64_t target, int64_t passes,
                       int64_t revision, bool alert, char *buffer, size_t size)
{
  snprintf(buffer, size,
           "OK REPORT count=%" PRId64 " sum=%" PRId64 " min=%" PRId64
           " max=%" PRId64 " mean=%" PRId64 " median=%" PRId64
           " p25=%" PRId64 " p75=%" PRId64 " outliers=%" PRId64
           " match=%" PRId64 " target=%" PRId64 " pass=%" PRId64
           " revision=%" PRId64 " alert=%s",
           stats->count, stats->sum, stats->minimum, stats->maximum, stats->mean,
           stats->median, stats->p25, stats->p75, stats->outliers, stats->matched,
           target, passes, revision, alert ? "yes" : "no");
}
