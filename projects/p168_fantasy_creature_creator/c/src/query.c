#include "app.h"

void cmd_list(World *world, const TokenList *toks) {
  long long lo = 0;
  long long hi = 0;
  if (toks->count != 4) {
    printf("ERR ARGS\n");
    return;
  }
  int slot = slot_index(toks->tokens[1]);
  if (slot < 0) {
    printf("ERR DOMAIN\n");
    return;
  }
  if (!parse_uint(toks->tokens[2], &lo)) {
    printf("ERR INT\n");
    return;
  }
  if (!parse_uint(toks->tokens[3], &hi)) {
    printf("ERR INT\n");
    return;
  }
  if (!in_range(lo, 1, 100) || !in_range(hi, 1, 100)) {
    printf("ERR RANGE\n");
    return;
  }
  if (lo > hi) {
    printf("ERR RANGE\n");
    return;
  }
  Creature sorted[MAX_ITEMS];
  int n = world_snapshot(world, sorted);
  int matches = 0;
  for (int i = 0; i < n; ++i) {
    int quality = sorted[i].quality[slot];
    if (quality >= (int)lo && quality <= (int)hi) {
      matches += 1;
    }
  }
  printf("LIST %d\n", matches);
  for (int i = 0; i < n; ++i) {
    int quality = sorted[i].quality[slot];
    if (quality < (int)lo) {
      continue;
    }
    if (quality > (int)hi) {
      continue;
    }
    printf("%s %d %s\n", sorted[i].cid, quality, sorted[i].name);
  }
}
