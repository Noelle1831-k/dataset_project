#include "app.h"

/* State transitions: client creation, plan advice, deactivation and ticks. */

int risk_target(int risk) {
  static const int table[6] = {0, 2000, 4000, 5500, 7000, 8500};
  if (risk < 1 || risk > 5) {
    return table[3];
  }
  return table[risk];
}

int alignment_points(int risk, int equity_bp, int alt_bp) {
  int target = risk_target(risk);
  int actual = equity_bp + alt_bp;
  int gap = actual - target;
  if (gap < 0) {
    gap = -gap;
  }
  if (gap >= 4000) {
    return 0;
  }
  return (4000 - gap) * 100 / 4000;
}

int coverage_points(long long capital, long long goal, int equity_bp, int alt_bp) {
  if (goal <= 0) {
    return 250;
  }
  int growth_bp = (equity_bp + alt_bp) * 3;
  long long projected = capital * (10000 + growth_bp) / 10000;
  if (projected >= goal) {
    return 400;
  }
  long long ratio = projected * 1000 / goal;
  return (int)(ratio * 300 / 1000);
}

int diversity_points(const int *alloc) {
  int used = 0;
  for (int i = 0; i < BUCKETS; i++) {
    if (alloc[i] > 0) {
      used++;
    }
  }
  return used * 50;
}

int score_plan(const Client *client, const int *alloc) {
  int equity_bp = alloc[2];
  int alt_bp = alloc[3];
  int base = alignment_points(client->risk, equity_bp, alt_bp);
  int cover = coverage_points(client->capital, client->goal, equity_bp, alt_bp);
  int bonus = diversity_points(alloc);
  int total = base + cover + bonus;
  if (total < 0) {
    return 0;
  }
  if (total > 1000) {
    return 1000;
  }
  return total;
}

const char *add_client(Store *store, int cid, const char *name, int risk,
                       long long capital, long long goal) {
  if (store_find(store, cid) >= 0) {
    return "DUP";
  }
  if (store_active_count(store) >= store->capacity) {
    return "CAP";
  }
  if (store->client_count >= MAX_CLIENTS) {
    return "CAP";
  }
  Client client;
  memset(&client, 0, sizeof(client));
  client.cid = cid;
  snprintf(client.name, NAME_MAX, "%s", name);
  client.risk = risk;
  client.capital = capital;
  client.goal = goal;
  for (int i = 0; i < BUCKETS; i++) {
    client.alloc[i] = 2500;
  }
  client.score = 0;
  client.active = true;
  store_add(store, &client);
  HistoryEntry entry;
  memset(&entry, 0, sizeof(entry));
  entry.kind = KIND_ADD;
  entry.cid = cid;
  store_push_history(store, &entry);
  return "";
}

const char *advise_client(Store *store, int cid, const int *alloc) {
  Client *client = store_client(store, cid);
  if (client == NULL) {
    return "NOTFOUND";
  }
  if (!client->active) {
    return "INACTIVE";
  }
  HistoryEntry entry;
  memset(&entry, 0, sizeof(entry));
  entry.kind = KIND_ADVISE;
  entry.cid = cid;
  entry.before_score = client->score;
  for (int i = 0; i < BUCKETS; i++) {
    entry.before_alloc[i] = client->alloc[i];
    client->alloc[i] = alloc[i];
  }
  client->score = score_plan(client, alloc);
  store_push_history(store, &entry);
  return "";
}

const char *delete_client(Store *store, int cid) {
  Client *client = store_client(store, cid);
  if (client == NULL) {
    return "NOTFOUND";
  }
  if (!client->active) {
    return "INACTIVE";
  }
  client->active = false;
  HistoryEntry entry;
  memset(&entry, 0, sizeof(entry));
  entry.kind = KIND_DELETE;
  entry.cid = cid;
  entry.before_active = true;
  store_push_history(store, &entry);
  return "";
}

void advance_ticks(Store *store, int steps) {
  HistoryEntry entry;
  memset(&entry, 0, sizeof(entry));
  entry.kind = KIND_STEP;
  entry.before_tick = store->tick;
  entry.before_wealth = store->wealth;
  entry.cap_count = store->client_count;
  for (int i = 0; i < store->client_count; i++) {
    entry.cap_cids[i] = store->clients[i].cid;
    entry.cap_values[i] = store->clients[i].capital;
  }
  int n = 0;
  while (n < steps) {
    store->tick += 1;
    for (int i = 0; i < store->client_count; i++) {
      Client *cl = &store->clients[i];
      if (!cl->active) {
        continue;
      }
      long long growth_bp = (cl->alloc[2] + cl->alloc[3]) * cl->risk;
      long long gain = cl->capital * growth_bp / 1000000;
      cl->capital += gain;
      long long fee = cl->score * cl->capital / 100000;
      store->wealth += fee;
    }
    n++;
  }
  store_push_history(store, &entry);
}
