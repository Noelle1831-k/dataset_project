#include "app.h"

static int cmp_rank(const void *a, const void *b) {
  const Unit *left = (const Unit *)a;
  const Unit *right = (const Unit *)b;
  if (left->power != right->power) {
    if (left->power > right->power) {
      return -1;
    }
    return 1;
  }
  if (left->sector != right->sector) {
    return left->sector - right->sector;
  }
  return left->id - right->id;
}

void cmd_rank(const World *world, char *tokens[], int count) {
  if (count != 2) {
    printf("ERR ARGS\n");
    return;
  }
  int limit = 0;
  if (!parse_positive(tokens[1], &limit)) {
    printf("ERR ARGS\n");
    return;
  }
  Unit rows[MAX_UNITS];
  int n = 0;
  int i = 0;
  while (i < world->unit_count) {
    if (world->units[i].status == ACTIVE) {
      rows[n] = world->units[i];
      n += 1;
    }
    i += 1;
  }
  qsort(rows, (size_t)n, sizeof(Unit), cmp_rank);
  if (limit > n) {
    limit = n;
  }
  printf("RANK %d\n", limit);
  i = 0;
  while (i < limit) {
    printf("R %d %d %s %d\n", i + 1, rows[i].id, rows[i].name, rows[i].power);
    i += 1;
  }
}
