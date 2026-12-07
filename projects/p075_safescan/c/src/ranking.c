#include "app.h"

static int compare_rank(const void *left, const void *right) {
  const Item *a = *(const Item *const *)left;
  const Item *b = *(const Item *const *)right;
  if (a->score != b->score) {
    return a->score < b->score ? 1 : -1;
  }
  if (a->id < b->id) {
    return -1;
  }
  if (a->id > b->id) {
    return 1;
  }
  return 0;
}

void cmd_rank(char tokens[][MAX_TOKEN], int count, Store *store) {
  if (count != 1) {
    printf("ERR SYNTAX\n");
    return;
  }
  long long limit = 0;
  ParseStatus status = parse_bounded(tokens[0], 1, 1000000, &limit);
  if (status == PARSE_SYNTAX) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (status == PARSE_RANGE) {
    printf("ERR RANGE\n");
    return;
  }
  Item *rows[10000];
  int total = collect_items(store, rows);
  qsort(rows, (size_t)total, sizeof(Item *), compare_rank);
  int returned = total;
  if ((int)limit < returned) {
    returned = (int)limit;
  }
  printf("RANK %d\n", returned);
  for (int i = 0; i < returned; i += 1) {
    printf("R %d %d %d\n", i + 1, rows[i]->id, rows[i]->score);
  }
}
