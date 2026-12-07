#include "app.h"

static int compare_int(const void *left, const void *right) {
  int a = *(const int *)left;
  int b = *(const int *)right;
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

static int median_of(int *scores, int length) {
  if (length == 0) {
    return 0;
  }
  qsort(scores, (size_t)length, sizeof(int), compare_int);
  int middle = length / 2;
  if (length % 2 == 1) {
    return scores[middle];
  }
  return (scores[middle - 1] + scores[middle]) / 2;
}

void cmd_stats(char tokens[][MAX_TOKEN], int count, Store *store) {
  (void)tokens;
  if (count != 0) {
    printf("ERR SYNTAX\n");
    return;
  }
  Item *rows[10000];
  int scores[10000];
  int total = collect_items(store, rows);
  int scanned = 0;
  int tampered = 0;
  long long sum = 0;
  int peak = 0;
  for (int i = 0; i < total; i += 1) {
    Item *item = rows[i];
    if (strcmp(item->status, "SCANNED") == 0) {
      scanned += 1;
    }
    if (item->tampered != 0) {
      tampered += 1;
    }
    sum += item->score;
    scores[i] = item->score;
    if (item->score > peak) {
      peak = item->score;
    }
  }
  int average = 0;
  if (total > 0) {
    average = (int)(sum / (long long)total);
  }
  printf("STATS count=%d scanned=%d alerts=%lld tampered=%d threshold=%d "
         "avg=%d median=%d max=%d undo=%d\n",
         total, scanned, store->alerts, tampered, store->threshold,
         average, median_of(scores, total), peak, store->hist_count);
}
