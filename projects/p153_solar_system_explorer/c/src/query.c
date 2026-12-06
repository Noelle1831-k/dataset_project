#include "app.h"

typedef struct {
  ll value;
  const char *bid;
} WindowPair;

static void sort_body_ptrs(Body **selected, int count) {
  for (int i = 1; i < count; i += 1) {
    Body *key = selected[i];
    int j = i - 1;
    while (j >= 0 && strcmp(selected[j]->bid, key->bid) > 0) {
      selected[j + 1] = selected[j];
      j -= 1;
    }
    selected[j + 1] = key;
  }
}

static void sort_pairs(WindowPair *pairs, int count) {
  for (int i = 1; i < count; i += 1) {
    WindowPair key = pairs[i];
    int j = i - 1;
    while (j >= 0) {
      int order = 0;
      if (pairs[j].value > key.value) {
        order = 1;
      } else if (pairs[j].value == key.value && strcmp(pairs[j].bid, key.bid) > 0) {
        order = 1;
      }
      if (!order) {
        break;
      }
      pairs[j + 1] = pairs[j];
      j -= 1;
    }
    pairs[j + 1] = key;
  }
}

void cmd_list(Store *store, Reply *reply, char tokens[][64], int ntok) {
  const char *kind_filter = NULL;
  const char *parent_filter = NULL;
  if (ntok == 3 && strcmp(tokens[1], "KIND") == 0) {
    if (!valid_kind(tokens[2])) {
      reply_add(reply, "ERR BAD_KIND");
      return;
    }
    kind_filter = tokens[2];
  } else if (ntok == 3 && strcmp(tokens[1], "PARENT") == 0) {
    if (!valid_id(tokens[2])) {
      reply_add(reply, "ERR BAD_ID");
      return;
    }
    parent_filter = tokens[2];
  } else if (ntok != 1) {
    reply_add(reply, "ERR SYNTAX");
    return;
  }
  Body *selected[MAX_BODIES];
  int count = 0;
  for (int i = 0; i < store->count; i += 1) {
    Body *body = &store->items[i];
    if (kind_filter != NULL && strcmp(body->kind, kind_filter) != 0) {
      continue;
    }
    if (parent_filter != NULL && strcmp(body->parent, parent_filter) != 0) {
      continue;
    }
    selected[count] = body;
    count += 1;
  }
  sort_body_ptrs(selected, count);
  char row[192];
  for (int i = 0; i < count; i += 1) {
    body_row(selected[i], row, sizeof(row));
    reply_add(reply, row);
  }
  char line[32];
  snprintf(line, sizeof(line), "COUNT %d", count);
  reply_add(reply, line);
}

void cmd_window(Store *store, Reply *reply, char tokens[][64], int ntok) {
  if (ntok != 4) {
    reply_add(reply, "ERR SYNTAX");
    return;
  }
  const char *metric = tokens[1];
  if (!valid_metric(metric)) {
    reply_add(reply, "ERR BAD_METRIC");
    return;
  }
  ll lo = 0;
  ll hi = 0;
  if (!parse_int_strict(tokens[2], &lo) || !parse_int_strict(tokens[3], &hi)) {
    reply_add(reply, "ERR BAD_VALUE");
    return;
  }
  if (lo > hi) {
    reply_add(reply, "ERR BAD_RANGE");
    return;
  }
  WindowPair pairs[MAX_BODIES];
  ll values[MAX_BODIES];
  int count = 0;
  for (int i = 0; i < store->count; i += 1) {
    ll value = metric_value(&store->items[i], metric);
    if (value < lo || value > hi) {
      continue;
    }
    pairs[count].value = value;
    pairs[count].bid = store->items[i].bid;
    values[count] = value;
    count += 1;
  }
  sort_pairs(pairs, count);
  char line[192];
  for (int i = 0; i < count; i += 1) {
    snprintf(line, sizeof(line), "%s %lld", pairs[i].bid, pairs[i].value);
    reply_add(reply, line);
  }
  aggregate_line(values, count, line, sizeof(line));
  reply_add(reply, line);
}
