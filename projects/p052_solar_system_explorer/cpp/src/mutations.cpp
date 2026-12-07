#include "app.hpp"

std::string op_init(Store &st, History &log, const std::vector<std::string> &args) {
  if (args.size() != 3) {
    return "ERR SYNTAX";
  }
  const std::string &ship_id = args[0];
  if (!valid_id(ship_id)) {
    return "ERR ARG";
  }
  int fuel = 0;
  int hull = 0;
  if (!parse_range(args[1], 0, 9999, fuel)) {
    return "ERR ARG";
  }
  if (!parse_range(args[2], 1, HULL_CAP, hull)) {
    return "ERR ARG";
  }
  if (find_ship(st, ship_id) != nullptr) {
    return "ERR DUP_ID";
  }
  if (st.count >= MAX_SHIPS) {
    return "ERR FULL";
  }
  push(log, st);
  add_ship(st, ship_id, fuel, hull);
  return "INIT " + ship_id + " pos=SOL fuel=" + std::to_string(fuel) +
    " hull=" + std::to_string(hull);
}

std::string op_visit(Store &st, History &log, const std::vector<std::string> &args) {
  if (args.size() != 2) {
    return "ERR SYNTAX";
  }
  const std::string &ship_id = args[0];
  if (!valid_id(ship_id)) {
    return "ERR ARG";
  }
  Ship *ship = find_ship(st, ship_id);
  if (ship == nullptr) {
    return "ERR NO_SHIP";
  }
  if (ship->lost) {
    return "ERR LOST";
  }
  int body_idx = find_body(args[1]);
  if (body_idx < 0) {
    return "ERR NO_BODY";
  }
  if (body_idx == ship->pos) {
    return "ERR SAME";
  }
  int cost = travel_cost(ship->pos, body_idx);
  if (ship->fuel < cost) {
    return "ERR FUEL";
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
      ship->lost = true;
      break;
    }
  }
  return "VISIT " + ship_id + " " + BODIES[body_idx].code + " cost=" + std::to_string(cost) +
    " fuel=" + std::to_string(ship->fuel) + " hull=" + std::to_string(ship->hull) +
    " status=" + status_text(*ship);
}

std::string op_scan(Store &st, History &log, const std::vector<std::string> &args) {
  if (args.size() != 1) {
    return "ERR SYNTAX";
  }
  const std::string &ship_id = args[0];
  if (!valid_id(ship_id)) {
    return "ERR ARG";
  }
  Ship *ship = find_ship(st, ship_id);
  if (ship == nullptr) {
    return "ERR NO_SHIP";
  }
  if (ship->lost) {
    return "ERR LOST";
  }
  int body_idx = ship->pos;
  if (body_idx == 0) {
    return "ERR NO_DATA";
  }
  if (ship->scanned[body_idx] != 0) {
    return "ERR DUP_SCAN";
  }
  int gain = BODIES[body_idx].sci;
  if (gain <= 0) {
    return "ERR NO_DATA";
  }
  push(log, st);
  ship->science += gain;
  ship->scans += 1;
  ship->scanned[body_idx] = 1;
  return "SCAN " + ship_id + " " + BODIES[body_idx].code + " gain=" + std::to_string(gain) +
    " science=" + std::to_string(ship->science) + " scans=" + std::to_string(ship->scans);
}

std::string op_repair(Store &st, History &log, const std::vector<std::string> &args) {
  if (args.size() != 2) {
    return "ERR SYNTAX";
  }
  const std::string &ship_id = args[0];
  if (!valid_id(ship_id)) {
    return "ERR ARG";
  }
  int units = 0;
  if (!parse_range(args[1], 1, 50, units)) {
    return "ERR ARG";
  }
  Ship *ship = find_ship(st, ship_id);
  if (ship == nullptr) {
    return "ERR NO_SHIP";
  }
  if (ship->lost) {
    return "ERR LOST";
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
    return "ERR NO_RESOURCE";
  }
  push(log, st);
  ship->hull += repaired;
  ship->fuel -= repaired * 3;
  return "REPAIR " + ship_id + " units=" + std::to_string(repaired) +
    " hull=" + std::to_string(ship->hull) + " fuel=" + std::to_string(ship->fuel);
}
