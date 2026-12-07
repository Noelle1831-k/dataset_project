#include "app.h"

/* Filtering, range scans, listing and predicate matching over clients. */

bool match_risk(const Client *client, int risk) {
  if (risk < 0) {
    return true;
  }
  return client->risk == risk;
}

bool match_active(const Client *client) {
  return client->active;
}

int select_clients(const Store *store, int risk, int *out, int max_out) {
  int count = 0;
  for (int i = 0; i < store->client_count; i++) {
    const Client *cl = &store->clients[i];
    if (!match_active(cl)) {
      continue;
    }
    if (!match_risk(cl, risk)) {
      continue;
    }
    if (count >= max_out) {
      break;
    }
    out[count] = i;
    count++;
  }
  return count;
}

int range_scan(const Store *store, long long low_cap, long long high_cap,
               int *out, int max_out) {
  int count = 0;
  int i = 0;
  while (i < store->client_count) {
    const Client *cl = &store->clients[i];
    i++;
    if (!cl->active) {
      continue;
    }
    if (cl->capital < low_cap) {
      continue;
    }
    if (cl->capital > high_cap) {
      continue;
    }
    if (count < max_out) {
      out[count] = i - 1;
      count++;
    }
  }
  return count;
}

int find_by_name(const Store *store, const char *name) {
  for (int i = 0; i < store->client_count; i++) {
    if (store->clients[i].active && strcmp(store->clients[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

void client_line(const Client *client, char *out, size_t cap) {
  int active = client->active ? 1 : 0;
  snprintf(out, cap, "CLIENT %d %s %d %d %lld %lld %d",
           client->cid, client->name, client->risk, active,
           client->capital, client->goal, client->score);
}

void alloc_line(const Client *client, char *out, size_t cap) {
  snprintf(out, cap, "ALLOC %d %d %d %d",
           client->alloc[0], client->alloc[1],
           client->alloc[2], client->alloc[3]);
}

int distinct_risks(const Store *store, int *out, int max_out) {
  bool seen[6] = {false, false, false, false, false, false};
  for (int i = 0; i < store->client_count; i++) {
    if (store->clients[i].active) {
      int risk = store->clients[i].risk;
      if (risk >= 1 && risk <= 5) {
        seen[risk] = true;
      }
    }
  }
  int count = 0;
  for (int r = 1; r <= 5; r++) {
    if (seen[r]) {
      if (count < max_out) {
        out[count] = r;
        count++;
      }
    }
  }
  return count;
}
