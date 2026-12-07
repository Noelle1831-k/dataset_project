#include "app.hpp"

std::vector<std::string> query_lines(State& state, const std::vector<std::string>& args) {
  std::vector<std::string> lines;
  if (!state.inited) {
    lines.push_back("ERR NO_INIT");
    return lines;
  }
  if (args.size() != 1) {
    lines.push_back("ERR SYNTAX");
    return lines;
  }
  const std::string& target = args[0];
  char buf[192];
  if (target == "BASE") {
    snprintf(buf, sizeof(buf), "BASE HP=%d MAX=%d CREDITS=%d TICK=%d",
             state.base_hp, state.base_max, state.credits, state.tick);
    lines.push_back(std::string(buf));
    return lines;
  }
  if (target == "ARSENAL") {
    return rifle_table_lines();
  }
  if (target == "TICK") {
    snprintf(buf, sizeof(buf), "TICK %d", state.tick);
    lines.push_back(std::string(buf));
    return lines;
  }
  if (target == "ENEMIES") {
    snprintf(buf, sizeof(buf), "ENEMIES %d", static_cast<int>(state.enemies.size()));
    lines.push_back(std::string(buf));
    for (size_t i = 0; i < state.enemies.size(); i += 1) {
      snprintf(buf, sizeof(buf), "ENEMY %d HP=%d POS=%d,%d",
               state.enemies[i].id, state.enemies[i].hp,
               state.enemies[i].x, state.enemies[i].y);
      lines.push_back(std::string(buf));
    }
    return lines;
  }
  Unit *unit = find_unit(state, target);
  if (unit == NULL) {
    lines.push_back("ERR NO_UNIT");
    return lines;
  }
  const char *rifle = "NONE";
  if (unit->rifle_idx >= 0 && unit->rifle_idx < 3) {
    rifle = RIFLES[unit->rifle_idx].name.c_str();
  }
  snprintf(buf, sizeof(buf),
           "UNIT %s RIFLE=%s POWER=%d LEVEL=%d KILLS=%d SHOTS=%d HITS=%d ACC=%d POS=%d,%d",
           unit->id.c_str(), rifle, unit->power, unit->level, unit->kills,
           unit->shots, unit->hits, acc_bps(*unit), unit->x, unit->y);
  lines.push_back(std::string(buf));
  return lines;
}
