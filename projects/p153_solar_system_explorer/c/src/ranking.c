#include "app.h"

typedef struct {
  ll value;
  const char *bid;
} RankPair;

static void rank_pairs(RankPair *pairs, int count) {
  for (int i = 1; i < count; i += 1) {
    RankPair key = pairs[i];
    int j = i - 1;
    while (j >= 0) {
      int after = 0;
      if (pairs[j].value < key.value) {
        after = 1;
      } else if (pairs[j].value == key.value && strcmp(pairs[j].bid, key.bid) > 0) {
        after = 1;
      }
      if (!after) {
        break;
      }
      pairs[j + 1] = pairs[j];
      j -= 1;
    }
    pairs[j + 1] = key;
  }
}

void cmd_topk(Store *store, Reply *reply, char tokens[][64], int ntok) {
  if (ntok != 3) {
    reply_add(reply, "ERR SYNTAX");
    return;
  }
  const char *metric = tokens[1];
  if (!valid_metric(metric)) {
    reply_add(reply, "ERR BAD_METRIC");
    return;
  }
  ll k = 0;
  if (!parse_int_strict(tokens[2], &k)) {
    reply_add(reply, "ERR BAD_VALUE");
    return;
  }
  if (k < 1 || k > MAX_K) {
    reply_add(reply, "ERR LIMIT");
    return;
  }
  RankPair pairs[MAX_BODIES];
  for (int i = 0; i < store->count; i += 1) {
    pairs[i].value = metric_value(&store->items[i], metric);
    pairs[i].bid = store->items[i].bid;
  }
  rank_pairs(pairs, store->count);
  int emitted = (int)k;
  if (emitted > store->count) {
    emitted = store->count;
  }
  char line[96];
  int index = 0;
  while (index < emitted) {
    snprintf(line, sizeof(line), "%d %s %lld", index + 1, pairs[index].bid, pairs[index].value);
    reply_add(reply, line);
    index += 1;
  }
  snprintf(line, sizeof(line), "END %d", emitted);
  reply_add(reply, line);
}
