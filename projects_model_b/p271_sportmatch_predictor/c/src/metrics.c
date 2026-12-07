#include "common.h"

static int cmp_i64(const void *left, const void *right) {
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

int64_t met_mean(const int64_t *values, int count) {
  int64_t total = 0;

  if (count <= 0) {
    return 0;
  }
  for (int i = 0; i < count; ++i) {
    total += values[i];
  }
  return total / (int64_t)count;
}

int64_t met_median(int64_t *values, int count) {
  if (count <= 0) {
    return 0;
  }
  qsort(values, (size_t)count, sizeof(int64_t), cmp_i64);
  if (count % 2 == 1) {
    return values[count / 2];
  }
  return (values[count / 2 - 1] + values[count / 2]) / 2;
}

int64_t met_percentile90(int64_t *values, int count) {
  int index = 0;

  if (count <= 0) {
    return 0;
  }
  qsort(values, (size_t)count, sizeof(int64_t), cmp_i64);
  index = (count * 90) / 100;
  if (index >= count) {
    index = count - 1;
  }
  return values[index];
}

void met_prediction_line(const Match *match, Output *out) {
  out_line(out, "PREDICT %s HOME=%" PRId64 " DRAW=%" PRId64 " AWAY=%" PRId64
           " PICK=%s CONF=%" PRId64, match->mid, match->p_home, match->p_draw,
           match->p_away, match->pick, match->confidence);
}

void met_result_line(const Match *match, Output *out) {
  out_line(out, "RESULT %s OUTCOME=%s SCORE=%" PRId64 " HIT=%" PRId64,
           match->mid, match->outcome, match->score, match->hit);
}

void met_report_lines(const Match *match, Output *out) {
  out_line(out, "REPORT %s", match->mid);
  out_line(out, "SPORT=%s HOME=%s AWAY=%s STATUS=%s", match->sport, match->home,
           match->away, dom_status_name(match->status));
  out_line(out, "FORM_HOME=%" PRId64 " FORM_AWAY=%" PRId64 " ADVANTAGE=%" PRId64
           " H2H=%" PRId64, match->form_home, match->form_away,
           match->advantage, match->h2h);
  if (match->status == MATCH_PENDING) {
    out_line(out, "PROB PENDING");
    out_line(out, "PICK=NONE CONF=0");
    return;
  }
  out_line(out, "PROB HOME=%" PRId64 " DRAW=%" PRId64 " AWAY=%" PRId64,
           match->p_home, match->p_draw, match->p_away);
  out_line(out, "PICK=%s CONF=%" PRId64, match->pick, match->confidence);
}

void met_stats_lines(const Registry *reg, Output *out) {
  Counts counts = reg_counts(reg);
  const int total = reg_count(reg) > 0 ? reg_count(reg) : 1;
  int64_t *probabilities = (int64_t *)malloc(sizeof(int64_t) * (size_t)total);
  int64_t *scores = (int64_t *)malloc(sizeof(int64_t) * (size_t)total);
  int probability_count = 0;
  int score_count = 0;
  int64_t hits = 0;
  const Match *best = srch_best(reg);

  if (probabilities == NULL || scores == NULL) {
    free(probabilities);
    free(scores);
    out_error(out, "NO_MEMORY");
    return;
  }
  for (int i = 0; i < reg->count; ++i) {
    if (reg->items[i].status != MATCH_PENDING) {
      probabilities[probability_count] = reg->items[i].p_home;
      probability_count += 1;
    }
    if (reg->items[i].status == MATCH_RESOLVED) {
      scores[score_count] = reg->items[i].score;
      hits += reg->items[i].hit;
      score_count += 1;
    }
  }
  const int64_t hit_rate = score_count == 0 ? 0 : (hits * BASIS) / (int64_t)score_count;
  out_line(out, "STATS MATCHES=%d PENDING=%" PRId64 " PREDICTED=%" PRId64 " RESOLVED=%" PRId64,
           reg->count, counts.pending, counts.predicted, counts.resolved);
  out_line(out, "MEAN_HOME=%" PRId64 " MEDIAN_HOME=%" PRId64 " P90_HOME=%" PRId64,
           met_mean(probabilities, probability_count),
           met_median(probabilities, probability_count),
           met_percentile90(probabilities, probability_count));
  out_line(out, "HITS=%" PRId64 " HIT_RATE=%" PRId64 " MEAN_SCORE=%" PRId64,
           hits, hit_rate, met_mean(scores, score_count));
  out_line(out, "BEST=%s", best == NULL ? "NONE" : best->mid);
  free(probabilities);
  free(scores);
}
