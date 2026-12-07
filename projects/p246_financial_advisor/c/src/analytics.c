#include "app.h"

/* Aggregate statistics: integer means, medians, totals and report rows. */

int total_clients(const Store *store) {
  return store->client_count;
}

long long total_capital(const Store *store) {
  long long total = 0;
  for (int i = 0; i < store->client_count; i++) {
    if (store->clients[i].active) {
      total += store->clients[i].capital;
    }
  }
  return total;
}

int mean_score(const Store *store) {
  long long total = 0;
  int count = 0;
  for (int i = 0; i < store->client_count; i++) {
    if (!store->clients[i].active) {
      continue;
    }
    total += store->clients[i].score;
    count++;
  }
  if (count == 0) {
    return 0;
  }
  return (int)(total / count);
}

int median_score(const Store *store) {
  int scores[MAX_CLIENTS];
  int count = 0;
  for (int i = 0; i < store->client_count; i++) {
    if (store->clients[i].active) {
      scores[count] = store->clients[i].score;
      count++;
    }
  }
  if (count == 0) {
    return 0;
  }
  int i = 1;
  while (i < count) {
    int key = scores[i];
    int j = i - 1;
    while (j >= 0 && scores[j] > key) {
      scores[j + 1] = scores[j];
      j--;
    }
    scores[j + 1] = key;
    i++;
  }
  int mid = count / 2;
  if (count % 2 == 1) {
    return scores[mid];
  }
  return (scores[mid - 1] + scores[mid]) / 2;
}

int outlier_count(const Store *store) {
  if (store->client_count == 0) {
    return 0;
  }
  int avg = mean_score(store);
  int hits = 0;
  for (int i = 0; i < store->client_count; i++) {
    if (!store->clients[i].active) {
      continue;
    }
    int delta = store->clients[i].score - avg;
    if (delta < 0) {
      delta = -delta;
    }
    if (delta > 250) {
      hits++;
    }
  }
  return hits;
}

long long growth_projection(const Client *client, int ticks) {
  long long cap = client->capital;
  int n = 0;
  while (n < ticks) {
    long long growth_bp = (client->alloc[2] + client->alloc[3]) * client->risk;
    cap += cap * growth_bp / 1000000;
    n++;
  }
  return cap;
}

void stats_line(const Store *store, char *out, size_t cap) {
  int best = -1;
  int worst = -1;
  best_worst(store, &best, &worst);
  char best_tok[16];
  char worst_tok[16];
  if (best < 0) {
    snprintf(best_tok, sizeof(best_tok), "-");
  } else {
    snprintf(best_tok, sizeof(best_tok), "%d", best);
  }
  if (worst < 0) {
    snprintf(worst_tok, sizeof(worst_tok), "-");
  } else {
    snprintf(worst_tok, sizeof(worst_tok), "%d", worst);
  }
  snprintf(out, cap, "STATS %d %d %d %lld %lld %lld %s %s",
           total_clients(store), store_active_count(store), mean_score(store),
           total_capital(store), store->wealth, store->tick, best_tok, worst_tok);
}

void state_line(const Store *store, char *out, size_t cap) {
  snprintf(out, cap, "STATE %lld %lld %d %d %d %d",
           store->tick, store->wealth, store->client_count,
           store_active_count(store), store->capacity, store->history_count);
}
