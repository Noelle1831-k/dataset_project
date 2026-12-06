#include "app.h"

static void totals(State *st, long long stats[6]) {
  long long nrest = st->nrest;
  long long ndish = st->ndish;
  long long nmenu = st->nmenu;
  long long nlines = 0;
  long long items = 0;
  long long subtotal = 0;
  for (int i = 0; i < st->nmenu; i += 1) {
    nlines += st->menu[i].nlines;
    items += menu_items(&st->menu[i]);
    subtotal += menu_subtotal(st, &st->menu[i]);
  }
  stats[0] = nrest;
  stats[1] = ndish;
  stats[2] = nmenu;
  stats[3] = nlines;
  stats[4] = items;
  stats[5] = subtotal;
}

static int tag_stats(State *st, char *best, int *out_count, long long *out_avg) {
  char tags[MAX_DISH][16];
  int counts[MAX_DISH];
  long long sums[MAX_DISH];
  int used = 0;
  for (int i = 0; i < st->ndish; i += 1) {
    Dish *dish = &st->dish[i];
    int slot = -1;
    for (int j = 0; j < used; j += 1) {
      if (strcmp(tags[j], dish->tag) == 0) {
        slot = j;
        break;
      }
    }
    if (slot < 0) {
      slot = used;
      copy_field(tags[slot], sizeof(tags[slot]), dish->tag);
      counts[slot] = 0;
      sums[slot] = 0;
      used += 1;
    }
    counts[slot] += 1;
    sums[slot] += dish->price;
  }
  int pick = -1;
  for (int i = 0; i < used; i += 1) {
    if (pick < 0 || counts[i] > counts[pick]
        || (counts[i] == counts[pick] && strcmp(tags[i], tags[pick]) < 0)) {
      pick = i;
    }
  }
  if (pick < 0) {
    return 0;
  }
  copy_field(best, 16, tags[pick]);
  *out_count = counts[pick];
  *out_avg = sums[pick] / counts[pick];
  return 1;
}

void cmd_stats(State *st, History *hist, const Tokens *args) {
  long long stats[6];
  char best_tag[16];
  int tag_count = 0;
  long long tag_avg = 0;
  (void)hist;
  if (args->count != 0) {
    emit_err("ARGS");
    return;
  }
  totals(st, stats);
  printf("STATS %lld %lld %lld %lld %lld %lld\n", stats[0], stats[1], stats[2],
         stats[3], stats[4], stats[5]);
  int top_count = 0;
  Restaurant *top = top_restaurant(st, &top_count);
  if (top == NULL) {
    printf("TOP - 0\n");
  } else {
    printf("TOP %s %d\n", top->id, top_count);
  }
  if (!tag_stats(st, best_tag, &tag_count, &tag_avg)) {
    printf("TAG - 0 0\n");
  } else {
    printf("TAG %s %d %lld\n", best_tag, tag_count, tag_avg);
  }
}
