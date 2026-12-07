#include "app.hpp"

#include <algorithm>

std::vector<int> body_order() {
  std::vector<int> order;
  for (int i = 0; i < BODY_COUNT; i += 1) {
    order.push_back(i);
  }
  std::sort(order.begin(), order.end(), [](int left, int right) {
    if (BODIES[left].dist != BODIES[right].dist) {
      return BODIES[left].dist < BODIES[right].dist;
    }
    return std::string(BODIES[left].code) < std::string(BODIES[right].code);
  });
  return order;
}

bool matches(const std::string &mode, int body_idx, const Ship &ship) {
  const Body &body = BODIES[body_idx];
  if (mode == "scanned") {
    return ship.scanned[body_idx] == 1;
  }
  if (mode == "unscanned") {
    if (body_idx == 0) {
      return false;
    }
    return ship.scanned[body_idx] == 0;
  }
  if (mode == "hazard") {
    return body.hazard > 0;
  }
  if (mode == "reachable") {
    return travel_cost(ship.pos, body_idx) <= ship.fuel;
  }
  return true;
}

std::string body_line(int body_idx, const Ship &ship) {
  const Body &body = BODIES[body_idx];
  int cost = travel_cost(ship.pos, body_idx);
  return "BODY " + std::string(body.code) + " kind=" + body.kind +
    " dist=" + std::to_string(body.dist) + " sci=" + std::to_string(body.sci) +
    " parent=" + body.parent + " visited=" + std::to_string(ship.visited[body_idx]) +
    " scanned=" + std::to_string(ship.scanned[body_idx]) +
    " cost=" + std::to_string(cost);
}

std::string op_catalog(const Store &st, const std::vector<std::string> &args) {
  if (args.empty() || args.size() > 2) {
    return "ERR SYNTAX";
  }
  const std::string &ship_id = args[0];
  if (!valid_id(ship_id)) {
    return "ERR ARG";
  }
  const Ship *ship = find_ship(st, ship_id);
  if (ship == nullptr) {
    return "ERR NO_SHIP";
  }
  std::string mode = "all";
  if (args.size() == 2) {
    mode = args[1];
    bool known = false;
    const char *filters[5] = {"all", "scanned", "unscanned", "hazard", "reachable"};
    for (int i = 0; i < 5; i += 1) {
      if (mode == filters[i]) {
        known = true;
        break;
      }
    }
    if (!known) {
      return "ERR ARG";
    }
  }
  std::vector<int> order = body_order();
  std::vector<std::string> lines;
  for (std::size_t i = 0; i < order.size(); i += 1) {
    int body_idx = order[i];
    if (matches(mode, body_idx, *ship)) {
      lines.push_back(body_line(body_idx, *ship));
    }
  }
  std::string header = "CATALOG " + ship_id + " " + mode +
    " count=" + std::to_string(lines.size());
  if (lines.empty()) {
    return header;
  }
  std::string joined;
  for (std::size_t i = 0; i < lines.size(); i += 1) {
    if (i > 0) {
      joined += "\n";
    }
    joined += lines[i];
  }
  return header + "\n" + joined;
}
