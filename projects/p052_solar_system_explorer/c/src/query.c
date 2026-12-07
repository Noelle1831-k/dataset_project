#include "app.h"

static const char *FILTERS[] = {"all", "scanned", "unscanned", "hazard", "reachable"};

int body_order(int *order) {
  int n = BODY_COUNT;
  for (int i = 0; i < n; i += 1) {
    order[i] = i;
  }
  for (int i = 1; i < n; i += 1) {
    int key = order[i];
    int j = i - 1;
    while (j >= 0) {
      int prior = order[j];
      int pdist = BODIES[prior].dist;
      int kdist = BODIES[key].dist;
      bool before = pdist < kdist ||
          (pdist == kdist && strcmp(BODIES[prior].code, BODIES[key].code) <= 0);
      if (before) {
        break;
      }
      order[j + 1] = order[j];
      j -= 1;
    }
    order[j + 1] = key;
  }
  return n;
}

int matches(const char *mode, int body_idx, const Ship *ship) {
  const Body *body = &BODIES[body_idx];
  if (strcmp(mode, "scanned") == 0) {
    return ship->scanned[body_idx] == 1;
  }
  if (strcmp(mode, "unscanned") == 0) {
    if (body_idx == 0) {
      return 0;
    }
    return ship->scanned[body_idx] == 0;
  }
  if (strcmp(mode, "hazard") == 0) {
    return body->hazard > 0;
  }
  if (strcmp(mode, "reachable") == 0) {
    return travel_cost(ship->pos, body_idx) <= ship->fuel;
  }
  return 1;
}

int body_line(int body_idx, const Ship *ship, char *out, size_t cap) {
  const Body *body = &BODIES[body_idx];
  int cost = travel_cost(ship->pos, body_idx);
  return snprintf(out, cap,
      "BODY %s kind=%s dist=%d sci=%d parent=%s visited=%d scanned=%d cost=%d",
      body->code, body->kind, body->dist, body->sci, body->parent,
      ship->visited[body_idx], ship->scanned[body_idx], cost);
}

int op_catalog(Store *st, char (*args)[TOKEN_MAX], int argc, char *out, size_t cap) {
  if (argc < 1 || argc > 2) {
    return snprintf(out, cap, "ERR SYNTAX");
  }
  if (!valid_id(args[0])) {
    return snprintf(out, cap, "ERR ARG");
  }
  Ship *ship = find_ship(st, args[0]);
  if (ship == NULL) {
    return snprintf(out, cap, "ERR NO_SHIP");
  }
  const char *mode = "all";
  if (argc == 2) {
    mode = args[1];
    bool known = false;
    for (int i = 0; i < 5; i += 1) {
      if (strcmp(FILTERS[i], mode) == 0) {
        known = true;
        break;
      }
    }
    if (!known) {
      return snprintf(out, cap, "ERR ARG");
    }
  }
  int order[BODY_COUNT];
  body_order(order);
  size_t used = (size_t)snprintf(out, cap, "CATALOG %s %s count=",
      args[0], mode);
  int count = 0;
  for (int i = 0; i < BODY_COUNT; i += 1) {
    if (matches(mode, order[i], ship)) {
      count += 1;
    }
  }
  used += (size_t)snprintf(out + used, cap - used, "%d", count);
  char line[512];
  for (int i = 0; i < BODY_COUNT; i += 1) {
    int idx = order[i];
    if (!matches(mode, idx, ship)) {
      continue;
    }
    body_line(idx, ship, line, sizeof(line));
    int written = snprintf(out + used, cap - used, "\n%s", line);
    if (written > 0) {
      used += (size_t)written;
    }
  }
  return (int)used;
}
