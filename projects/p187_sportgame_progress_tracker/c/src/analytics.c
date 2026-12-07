#include "app.h"

#define ELITE_SCORE 800LL
#define TEXT_CAP 192

long long safe_den(long long value) {
  return value > 0 ? value : 1;
}

long long mean_of(long long total, long long n) {
  if (n <= 0) {
    return 0;
  }
  return total / n;
}

long long median_of(const long long *scores, long long n) {
  if (n <= 0) {
    return 0;
  }
  if (n % 2 == 1) {
    return scores[n / 2];
  }
  long long left = scores[n / 2 - 1];
  long long right = scores[n / 2];
  return (left + right) / 2;
}

static int compare_scores(const void *left, const void *right) {
  long long first = *(const long long *)left;
  long long second = *(const long long *)right;
  if (first < second) {
    return -1;
  }
  if (first > second) {
    return 1;
  }
  return 0;
}

int stats_command(Tracker *tracker, char **tok, LineList *out) {
  if (!parse_word(tok[1], "ERR SPORT", 12, 0)) {
    return 0;
  }
  size_t count = 0;
  Entry *entries = collect_matches(tracker, tok[1], "", 0, &count);
  if (count > 0 && entries == NULL) {
    return 0;
  }

  long long n = (long long)count;
  long long total_min = 0;
  long long total_score = 0;
  long long best = 0;
  long long elite = 0;
  long long *scores = NULL;
  if (count > 0) {
    scores = (long long *)malloc(count * sizeof(long long));
    if (scores == NULL) {
      free(entries);
      set_error("ERR FULL");
      return 0;
    }
  }

  size_t idx = 0;
  while (idx < count) {
    const Entry *entry = &entries[idx];
    total_min += entry->minutes;
    total_score += entry->score;
    scores[idx] = entry->score;
    if (entry->score > best) {
      best = entry->score;
    }
    if (entry->score >= ELITE_SCORE) {
      elite += 1;
    }
    idx += 1;
  }
  if (count > 1) {
    qsort(scores, count, sizeof(long long), compare_scores);
  }

  long long mean = mean_of(total_score, n);
  long long median = median_of(scores, n);
  long long eff = (total_score * 1000) / safe_den(total_min);

  char text[TEXT_CAP];
  snprintf(text, sizeof(text),
           "STATS %s n=%lld min_total=%lld score_total=%lld mean_score=%lld "
           "median_score=%lld best_score=%lld elite=%lld eff=%lld",
           tok[1], n, total_min, total_score, mean, median, best, elite, eff);
  free(scores);
  free(entries);
  if (!lines_push(out, text)) {
    set_error("ERR FULL");
    return 0;
  }
  return 1;
}
