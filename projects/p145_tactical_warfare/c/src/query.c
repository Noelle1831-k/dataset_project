#include "app.h"

int matches_unit(const Unit *unit, int side, int kind, const int *box) {
  if (side >= 0 && unit->side != side) {
    return 0;
  }
  if (kind >= 0 && unit->kind != kind) {
    return 0;
  }
  if (box != NULL) {
    if (unit->x < box[0] || unit->x > box[2]) {
      return 0;
    }
    if (unit->y < box[1] || unit->y > box[3]) {
      return 0;
    }
  }
  return 1;
}

static int compare_uid(const void *first, const void *second) {
  const Unit *a = (const Unit *)first;
  const Unit *b = (const Unit *)second;
  return strcmp(a->uid, b->uid);
}

void query_scan(Battlefield *bf, const Tokens *tokens) {
  if (tokens->count != 7) {
    printf("ERR ARGS\n");
    return;
  }
  int side = parse_side(tokens->items[1]);
  int kind = parse_kind(tokens->items[2]);
  if (side == -2) {
    printf("ERR SIDE\n");
    return;
  }
  if (kind == -2) {
    printf("ERR KIND\n");
    return;
  }
  long long vals[4] = {0, 0, 0, 0};
  for (int i = 0; i < 4; i += 1) {
    if (!parse_uint(tokens->items[i + 3], &vals[i])) {
      printf("ERR ARGS\n");
      return;
    }
  }
  if (vals[0] >= bf->width || vals[2] >= bf->width) {
    printf("ERR BOUNDS\n");
    return;
  }
  if (vals[1] >= bf->height || vals[3] >= bf->height) {
    printf("ERR BOUNDS\n");
    return;
  }
  int x0 = (int)vals[0];
  int y0 = (int)vals[1];
  int x1 = (int)vals[2];
  int y1 = (int)vals[3];
  if (x0 > x1) {
    int swap_x = x0;
    x0 = x1;
    x1 = swap_x;
  }
  if (y0 > y1) {
    int swap_y = y0;
    y0 = y1;
    y1 = swap_y;
  }
  int box[4] = {x0, y0, x1, y1};
  Unit live[MAX_UNITS];
  int total = bf_live(bf, live);
  Unit selected[MAX_UNITS];
  int found = 0;
  for (int i = 0; i < total; i += 1) {
    if (matches_unit(&live[i], side, kind, box)) {
      selected[found] = live[i];
      found += 1;
    }
  }
  qsort(selected, (size_t)found, sizeof(Unit), compare_uid);
  for (int i = 0; i < found; i += 1) {
    printf("U %s %d %d %d %d %d %d\n", selected[i].uid, selected[i].side,
           selected[i].kind, selected[i].x, selected[i].y,
           selected[i].hp, selected[i].atk);
  }
  printf("END %d\n", found);
}

int count_side(Battlefield *bf, int side) {
  Unit live[MAX_UNITS];
  int total = bf_live(bf, live);
  int count = 0;
  for (int i = 0; i < total; i += 1) {
    if (live[i].side == side) {
      count += 1;
    }
  }
  return count;
}
