#include "app.hpp"

#include <algorithm>

int acc_bps(const Unit& unit) {
  if (unit.shots <= 0) {
    return 0;
  }
  return unit.hits * 10000 / unit.shots;
}

int mean_kills(const State& state) {
  int count = static_cast<int>(state.units.size());
  if (count == 0) {
    return 0;
  }
  return state.kills / count;
}

int median_kills(const State& state) {
  std::vector<int> values;
  for (size_t i = 0; i < state.units.size(); i += 1) {
    values.push_back(state.units[i].kills);
  }
  if (values.empty()) {
    return 0;
  }
  std::sort(values.begin(), values.end());
  int index = (static_cast<int>(values.size()) - 1) / 2;
  return values[index];
}

std::vector<std::string> stats_lines(const State& state) {
  std::vector<std::string> lines;
  if (!state.inited) {
    lines.push_back("ERR NO_INIT");
    return lines;
  }
  int rate = 0;
  if (state.shots > 0) {
    rate = state.hits * 10000 / state.shots;
  }
  char buf[256];
  snprintf(buf, sizeof(buf),
           "STATS UNITS=%d SHOTS=%d HITS=%d KILLS=%d LEAKS=%d ACC=%d CREDITS=%d BASE=%d TICK=%d AVG=%d MEDIAN=%d",
           static_cast<int>(state.units.size()), state.shots, state.hits, state.kills,
           state.leaks, rate, state.credits, state.base_hp, state.tick,
           mean_kills(state), median_kills(state));
  lines.push_back(std::string(buf));
  return lines;
}

std::vector<std::string> rifle_table_lines() {
  std::vector<std::string> lines;
  char head[32];
  snprintf(head, sizeof(head), "ARSENAL %d", 3);
  lines.push_back(std::string(head));
  for (int i = 0; i < 3; i += 1) {
    char buf[128];
    snprintf(buf, sizeof(buf), "RIFLE %s POWER=%d RANGE=%d ACC=%d COST=%d",
             RIFLES[i].name.c_str(), RIFLES[i].power, RIFLES[i].reach,
             RIFLES[i].acc, RIFLES[i].cost);
    lines.push_back(std::string(buf));
  }
  return lines;
}
