#include "app.hpp"

int ship_score(const Ship &ship) {
  return ship.science * 10 + ship.scans * 7 + ship.fuel * 2 + ship.hull * 3;
}

int median_of(const std::vector<int> &values) {
  if (values.empty()) {
    return 0;
  }
  std::vector<int> ordered = values;
  std::sort(ordered.begin(), ordered.end());
  int n = static_cast<int>(ordered.size());
  int mid = n / 2;
  if (n % 2 == 1) {
    return ordered[mid];
  }
  return (ordered[mid - 1] + ordered[mid]) / 2;
}

std::string op_report(const Store &st, const std::vector<std::string> &args) {
  if (args.size() != 1) {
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
  const char *pos_code = BODIES[ship->pos].code;
  std::string line = "REPORT " + ship_id + " pos=" + pos_code +
    " fuel=" + std::to_string(ship->fuel) + " hull=" + std::to_string(ship->hull) +
    " science=" + std::to_string(ship->science) + " scans=" + std::to_string(ship->scans) +
    " status=" + status_text(*ship);
  return line + "\nSCORE " + ship_id + " " + std::to_string(ship_score(*ship));
}

std::string op_stats(const Store &st, const std::vector<std::string> &args) {
  if (!args.empty()) {
    return "ERR SYNTAX";
  }
  int total = st.count;
  int scans = 0;
  int science = 0;
  int visited = 0;
  int lost = 0;
  for (int i = 0; i < st.count; i += 1) {
    const Ship &ship = st.ships[i];
    scans += ship.scans;
    science += ship.science;
    for (int j = 0; j < BODY_COUNT; j += 1) {
      visited += ship.visited[j];
    }
    if (ship.lost) {
      lost += 1;
    }
  }
  int mean = 0;
  if (total > 0) {
    mean = science / total;
  }
  std::vector<int> values;
  for (int i = 0; i < st.count; i += 1) {
    values.push_back(st.ships[i].science);
  }
  int median = median_of(values);
  std::string best = "-";
  if (st.count > 0) {
    int best_idx = 0;
    for (int i = 1; i < st.count; i += 1) {
      int current = ship_score(st.ships[i]);
      int chosen = ship_score(st.ships[best_idx]);
      if (current > chosen || (current == chosen && st.ships[i].id < st.ships[best_idx].id)) {
        best_idx = i;
      }
    }
    best = st.ships[best_idx].id;
  }
  return "STATS ships=" + std::to_string(total) + " scans=" + std::to_string(scans) +
    " science=" + std::to_string(science) + " mean=" + std::to_string(mean) +
    " median=" + std::to_string(median) + " best=" + best +
    " lost=" + std::to_string(lost) + " visited=" + std::to_string(visited);
}
