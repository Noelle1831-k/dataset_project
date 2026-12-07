#include "app.h"

static int parse_fuel(const char *text, int *out) {
  return parse_range(text, 0, 9999, out);
}

static int parse_hull(const char *text, int *out) {
  return parse_range(text, 1, HULL_CAP, out);
}

int op_init(Store *st, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap) {
  if (argc != 3) {
    return snprintf(out, cap, "ERR SYNTAX");
  }
  if (!valid_id(args[0])) {
    return snprintf(out, cap, "ERR ARG");
  }
  int fuel = 0;
  int hull = 0;
  if (!parse_fuel(args[1], &fuel) || !parse_hull(args[2], &hull)) {
    return snprintf(out, cap, "ERR ARG");
  }
  if (find_ship(st, args[0]) != NULL) {
    return snprintf(out, cap, "ERR DUP_ID");
  }
  if (st->count >= MAX_SHIPS) {
    return snprintf(out, cap, "ERR FULL");
  }
  push(log, st);
  add_ship(st, args[0], fuel, hull);
  return snprintf(out, cap, "INIT %s pos=SOL fuel=%d hull=%d",
      args[0], fuel, hull);
}

int op_visit(Store *st, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap) {
  if (argc != 2) {
    return snprintf(out, cap, "ERR SYNTAX");
  }
  if (!valid_id(args[0])) {
    return snprintf(out, cap, "ERR ARG");
  }
  Ship *ship = find_ship(st, args[0]);
  if (ship == NULL) {
    return snprintf(out, cap, "ERR NO_SHIP");
  }
  if (ship->lost) {
    return snprintf(out, cap, "ERR LOST");
  }
  int body_idx = find_body(args[1]);
  if (body_idx < 0) {
    return snprintf(out, cap, "ERR NO_BODY");
  }
  if (body_idx == ship->pos) {
    return snprintf(out, cap, "ERR SAME");
  }
  int cost = travel_cost(ship->pos, body_idx);
  if (ship->fuel < cost) {
    return snprintf(out, cap, "ERR FUEL");
  }
  push(log, st);
  ship->fuel -= cost;
  ship->pos = body_idx;
  ship->visited[body_idx] = 1;
  int hazard = BODIES[body_idx].hazard;
  while (hazard > 0) {
    ship->hull -= 1;
    hazard -= 1;
    if (ship->hull <= 0) {
      ship->hull = 0;
      ship->lost = 1;
      break;
    }
  }
  return snprintf(out, cap, "VISIT %s %s cost=%d fuel=%d hull=%d status=%s",
      args[0], BODIES[body_idx].code, cost, ship->fuel, ship->hull,
      status_text(ship));
}

int op_scan(Store *st, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap) {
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
  if (ship->lost) {
    return snprintf(out, cap, "ERR LOST");
  }
  int body_idx = ship->pos;
  if (body_idx == 0) {
    return snprintf(out, cap, "ERR NO_DATA");
  }
  if (ship->scanned[body_idx] != 0) {
    return snprintf(out, cap, "ERR DUP_SCAN");
  }
  int gain = BODIES[body_idx].sci;
  if (gain <= 0) {
    return snprintf(out, cap, "ERR NO_DATA");
  }
  push(log, st);
  ship->science += gain;
  ship->scans += 1;
  ship->scanned[body_idx] = 1;
  return snprintf(out, cap, "SCAN %s %s gain=%d science=%d scans=%d",
      args[0], BODIES[body_idx].code, gain, ship->science, ship->scans);
}

int op_repair(Store *st, History *log, char (*args)[TOKEN_MAX], int argc,
    char *out, size_t cap) {
  if (argc != 2) {
    return snprintf(out, cap, "ERR SYNTAX");
  }
  if (!valid_id(args[0])) {
    return snprintf(out, cap, "ERR ARG");
  }
  int units = 0;
  if (!parse_range(args[1], 1, 50, &units)) {
    return snprintf(out, cap, "ERR ARG");
  }
  Ship *ship = find_ship(st, args[0]);
  if (ship == NULL) {
    return snprintf(out, cap, "ERR NO_SHIP");
  }
  if (ship->lost) {
    return snprintf(out, cap, "ERR LOST");
  }
  int space = HULL_CAP - ship->hull;
  int budget = ship->fuel / 3;
  int repaired = units;
  if (repaired > space) {
    repaired = space;
  }
  if (repaired > budget) {
    repaired = budget;
  }
  if (repaired <= 0) {
    return snprintf(out, cap, "ERR NO_RESOURCE");
  }
  push(log, st);
  ship->hull += repaired;
  ship->fuel -= repaired * 3;
  return snprintf(out, cap, "REPAIR %s units=%d hull=%d fuel=%d",
      args[0], repaired, ship->hull, ship->fuel);
}
