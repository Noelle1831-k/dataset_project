#include "app.hpp"

const Body BODIES[BODY_COUNT] = {
  {"SOL", "star", 0, 0, "-", 0},
  {"MER", "planet", 58, 4, "-", 2},
  {"VEN", "planet", 108, 6, "-", 3},
  {"EAR", "planet", 150, 9, "-", 0},
  {"LUN", "moon", 150, 7, "EAR", 1},
  {"MAR", "planet", 228, 8, "-", 1},
  {"JUP", "planet", 778, 14, "-", 2},
  {"EUR", "moon", 778, 12, "JUP", 3},
  {"SAT", "planet", 1427, 13, "-", 0},
  {"TIT", "moon", 1427, 15, "SAT", 2},
  {"NEP", "planet", 4495, 11, "-", 4},
};

Store new_store() {
  Store st;
  st.count = 0;
  return st;
}

int find_body(const std::string &code) {
  for (int i = 0; i < BODY_COUNT; i += 1) {
    if (code == BODIES[i].code) {
      return i;
    }
  }
  return -1;
}

int travel_cost(int from_idx, int to_idx) {
  if (from_idx == to_idx) {
    return 0;
  }
  int delta = BODIES[from_idx].dist - BODIES[to_idx].dist;
  if (delta < 0) {
    delta = -delta;
  }
  return (delta * 3) / 100 + 1;
}

Ship *find_ship(Store &st, const std::string &id) {
  for (int i = 0; i < st.count; i += 1) {
    if (st.ships[i].id == id) {
      return &st.ships[i];
    }
  }
  return nullptr;
}

const Ship *find_ship(const Store &st, const std::string &id) {
  for (int i = 0; i < st.count; i += 1) {
    if (st.ships[i].id == id) {
      return &st.ships[i];
    }
  }
  return nullptr;
}

bool add_ship(Store &st, const std::string &id, int fuel, int hull) {
  if (st.count >= MAX_SHIPS) {
    return false;
  }
  Ship &ship = st.ships[st.count];
  ship.id = id;
  ship.fuel = fuel;
  ship.hull = hull;
  ship.pos = 0;
  ship.science = 0;
  ship.scans = 0;
  ship.lost = false;
  for (int i = 0; i < BODY_COUNT; i += 1) {
    ship.visited[i] = 0;
    ship.scanned[i] = 0;
  }
  ship.visited[0] = 1;
  st.count += 1;
  return true;
}

const char *status_text(const Ship &ship) {
  return ship.lost ? "lost" : "ok";
}
