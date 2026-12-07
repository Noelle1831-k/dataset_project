#include "app.h"

static int compare_ints(const void *left, const void *right) {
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

int ship_score(const Ship *ship) {
  return ship->science * 10 + ship->scans * 7 + ship->fuel * 2 + ship->hull * 3;
}

int median_of(const int *values, int n) {
  if (n <= 0) {
    return 0;
  }
  int ordered[MAX_SHIPS];
  for (int i = 0; i < n; i += 1) {
    ordered[i] = values[i];
  }
  qsort(ordered, (size_t)n, sizeof(int), compare_ints);
  int mid = n / 2;
  if (n % 2 == 1) {
    return ordered[mid];
  }
  return (ordered[mid - 1] + ordered[mid]) / 2;
}

int op_report(Store *st, char (*args)[TOKEN_MAX], int argc, char *out, size_t cap) {
  if (argc != 1) {
    return snprintf(out, cap, "ERR SYNTAX");
  }
  if (!valid_id(args[0])) {
    return snprintf(out, cap, "ERR ARG");
  }
  Ship *ship = find_ship(st, args[0]);
  if (ship == NULL) {
    return snprintf(out, cap, "ERR NO_SHIP");
  }
  return snprintf(out, cap,
      "REPORT %s pos=%s fuel=%d hull=%d science=%d scans=%d status=%s\n"
      "SCORE %s %d",
      args[0], BODIES[ship->pos].code, ship->fuel, ship->hull,
      ship->science, ship->scans, status_text(ship), args[0], ship_score(ship));
}

int op_stats(Store *st, char (*args)[TOKEN_MAX], int argc, char *out, size_t cap) {
  (void)args;
  if (argc != 0) {
    return snprintf(out, cap, "ERR SYNTAX");
  }
  int total = st->count;
  int scans = 0;
  int science = 0;
  int visited = 0;
  int lost = 0;
  for (int i = 0; i < total; i += 1) {
    Ship *ship = &st->ships[i];
    scans += ship->scans;
    science += ship->science;
    for (int b = 0; b < BODY_COUNT; b += 1) {
      visited += ship->visited[b];
    }
    if (ship->lost) {
      lost += 1;
    }
  }
  int mean = 0;
  if (total > 0) {
    mean = science / total;
  }
  int values[MAX_SHIPS];
  for (int i = 0; i < total; i += 1) {
    values[i] = st->ships[i].science;
  }
  int median = median_of(values, total);
  const char *best = "-";
  Ship *leader = NULL;
  for (int i = 0; i < total; i += 1) {
    Ship *ship = &st->ships[i];
    if (leader == NULL) {
      leader = ship;
      continue;
    }
    int score = ship_score(ship);
    int best_score = ship_score(leader);
    if (score > best_score ||
        (score == best_score && strcmp(ship->id, leader->id) < 0)) {
      leader = ship;
    }
  }
  if (leader != NULL) {
    best = leader->id;
  }
  return snprintf(out, cap,
      "STATS ships=%d scans=%d science=%d mean=%d median=%d best=%s "
      "lost=%d visited=%d",
      total, scans, science, mean, median, best, lost, visited);
}
