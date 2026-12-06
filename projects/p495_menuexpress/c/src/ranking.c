#include "app.h"

typedef struct {
  char rid[16];
  long long score;
  int n;
  long long avg;
} RankRow;

static int cmp_rank(const void *left, const void *right) {
  const RankRow *a = (const RankRow *)left;
  const RankRow *b = (const RankRow *)right;
  if (a->score != b->score) {
    return (a->score > b->score) ? -1 : 1;
  }
  if (a->n != b->n) {
    return (a->n > b->n) ? -1 : 1;
  }
  return strcmp(a->rid, b->rid);
}

static int build_rank_rows(State *st, const char *tag, RankRow *rows) {
  int used = 0;
  for (int i = 0; i < st->nrest; i += 1) {
    Restaurant *rest = &st->rest[i];
    int count = query_tag_count(st, rest->id, tag);
    if (count == 0) {
      continue;
    }
    long long price_sum = 0;
    long long cal_sum = 0;
    long long min_prep = -1;
    for (int j = 0; j < st->ndish; j += 1) {
      Dish *dish = &st->dish[j];
      if (strcmp(dish->rid, rest->id) != 0 || strcmp(dish->tag, tag) != 0) {
        continue;
      }
      price_sum += dish->price;
      cal_sum += dish->cal;
      if (min_prep < 0 || dish->prep < min_prep) {
        min_prep = dish->prep;
      }
    }
    if (min_prep < 0) {
      min_prep = 0;
    }
    copy_field(rows[used].rid, sizeof(rows[used].rid), rest->id);
    rows[used].score = (price_sum * 100) / count + cal_sum / count - min_prep / 10;
    rows[used].n = count;
    rows[used].avg = price_sum / count;
    used += 1;
  }
  return used;
}

void cmd_rank(State *st, History *hist, const Tokens *args) {
  RankRow rows[MAX_REST];
  long long k = 0;
  (void)hist;
  if (args->count != 2) {
    emit_err("ARGS");
    return;
  }
  if (!parse_int(args->tok[0], &k) || k < 1 || k > 50) {
    emit_err("BAD_NUM");
    return;
  }
  if (!valid_tag(args->tok[1])) {
    emit_err("BAD_TAG");
    return;
  }
  int used = build_rank_rows(st, args->tok[1], rows);
  if (used == 0) {
    emit_err("NO_MATCH");
    return;
  }
  qsort(rows, (size_t)used, sizeof(RankRow), cmp_rank);
  int limit = (int)k;
  if (limit > used) {
    limit = used;
  }
  for (int i = 0; i < limit; i += 1) {
    printf("RANK %d %s %lld %d %lld\n", i + 1, rows[i].rid, rows[i].score,
           rows[i].n, rows[i].avg);
  }
}

Restaurant *top_restaurant(State *st, int *out_count) {
  Restaurant *best = NULL;
  int best_count = 0;
  for (int i = 0; i < st->nrest; i += 1) {
    int count = dish_count_of(st, st->rest[i].id);
    if (count == 0) {
      continue;
    }
    if (best == NULL || count > best_count
        || (count == best_count && strcmp(st->rest[i].id, best->id) < 0)) {
      best = &st->rest[i];
      best_count = count;
    }
  }
  *out_count = best_count;
  return best;
}
