#include "app.h"

/* Deterministic multi-key ranking with explicit tie-breaking. */

bool rank_before(const Client *a, const Client *b) {
  if (a->score != b->score) {
    return a->score > b->score;
  }
  if (a->capital != b->capital) {
    return a->capital > b->capital;
  }
  if (a->cid != b->cid) {
    return a->cid < b->cid;
  }
  return false;
}

void insert_sort_clients(int *ids, int count, const Client *clients) {
  int i = 1;
  while (i < count) {
    int j = i;
    while (j > 0 && rank_before(&clients[ids[j]], &clients[ids[j - 1]])) {
      int tmp = ids[j - 1];
      ids[j - 1] = ids[j];
      ids[j] = tmp;
      j--;
    }
    i++;
  }
}

int top_k(const Store *store, int k, int *out, int max_out) {
  int pool[MAX_CLIENTS];
  int count = 0;
  for (int i = 0; i < store->client_count; i++) {
    if (!store->clients[i].active) {
      continue;
    }
    if (store->clients[i].score <= 0) {
      continue;
    }
    pool[count] = i;
    count++;
  }
  insert_sort_clients(pool, count, store->clients);
  int picked = 0;
  while (picked < k && picked < count && picked < max_out) {
    out[picked] = pool[picked];
    picked++;
  }
  return picked;
}

void best_worst(const Store *store, int *best_cid, int *worst_cid) {
  int ordered[MAX_CLIENTS];
  int count = 0;
  for (int i = 0; i < store->client_count; i++) {
    if (store->clients[i].active) {
      ordered[count] = i;
      count++;
    }
  }
  *best_cid = -1;
  *worst_cid = -1;
  if (count == 0) {
    return;
  }
  insert_sort_clients(ordered, count, store->clients);
  *best_cid = store->clients[ordered[0]].cid;
  *worst_cid = store->clients[ordered[count - 1]].cid;
}

int rank_positions(const Store *store, int *out, int max_out) {
  int ordered[MAX_CLIENTS];
  int count = 0;
  for (int i = 0; i < store->client_count; i++) {
    if (store->clients[i].active) {
      ordered[count] = i;
      count++;
    }
  }
  insert_sort_clients(ordered, count, store->clients);
  int picked = 0;
  while (picked < count && picked < max_out) {
    out[picked] = store->clients[ordered[picked]].cid;
    picked++;
  }
  return picked;
}
