#include "app.hpp"

#include <algorithm>

std::vector<Ship> ranked_ships(const Store &st) {
  std::vector<Ship> ships;
  for (int i = 0; i < st.count; i += 1) {
    ships.push_back(st.ships[i]);
  }
  std::sort(ships.begin(), ships.end(), [](const Ship &left, const Ship &right) {
    int left_score = ship_score(left);
    int right_score = ship_score(right);
    if (left_score != right_score) {
      return left_score > right_score;
    }
    return left.id < right.id;
  });
  return ships;
}

std::string op_rank(const Store &st, const std::vector<std::string> &args) {
  if (args.size() != 1) {
    return "ERR SYNTAX";
  }
  int limit = 0;
  if (!parse_range(args[0], 1, 20, limit)) {
    return "ERR ARG";
  }
  std::vector<Ship> ships = ranked_ships(st);
  int shown = limit;
  if (shown > static_cast<int>(ships.size())) {
    shown = static_cast<int>(ships.size());
  }
  std::vector<std::string> lines;
  int i = 0;
  while (i < shown) {
    const Ship &ship = ships[i];
    lines.push_back("RANK " + std::to_string(i + 1) + " " + ship.id + " " +
      std::to_string(ship_score(ship)));
    i += 1;
  }
  lines.push_back("RANKED " + std::to_string(shown) + " total=" +
    std::to_string(ships.size()));
  std::string joined;
  for (std::size_t j = 0; j < lines.size(); j += 1) {
    if (j > 0) {
      joined += "\n";
    }
    joined += lines[j];
  }
  return joined;
}
