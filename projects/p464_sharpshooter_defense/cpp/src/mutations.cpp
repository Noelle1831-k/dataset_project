#include "app.hpp"

std::vector<std::string> cmd_init(State& state, const std::vector<std::string>& args) {
  std::vector<std::string> lines;
  if (args.size() != 4) {
    lines.push_back("ERR SYNTAX");
    return lines;
  }
  int w = 0;
  int h = 0;
  int hp = 0;
  int credits = 0;
  if (!parse_integer(args[0], w) || !parse_integer(args[1], h) ||
      !parse_integer(args[2], hp) || !parse_integer(args[3], credits)) {
    lines.push_back("ERR ARG");
    return lines;
  }
  if (w < 1 || w > 40 || h < 1 || h > 40) {
    lines.push_back("ERR BOUNDS");
    return lines;
  }
  if (hp < 1 || hp > 100000 || credits < 0 || credits > 1000000) {
    lines.push_back("ERR ARG");
    return lines;
  }
  reset_state(state, w, h, hp, credits);
  char buf[128];
  snprintf(buf, sizeof(buf), "OK INIT W=%d H=%d BASE=%d CREDITS=%d", w, h, hp, credits);
  lines.push_back(std::string(buf));
  return lines;
}

std::vector<std::string> cmd_deploy(State& state, const std::vector<std::string>& args) {
  std::vector<std::string> lines;
  if (!state.inited) {
    lines.push_back("ERR NO_INIT");
    return lines;
  }
  if (args.size() != 4) {
    lines.push_back("ERR SYNTAX");
    return lines;
  }
  int x = 0;
  int y = 0;
  bool coords_ok = parse_integer(args[1], x) && parse_integer(args[2], y);
  if (!valid_id(args[0]) || !coords_ok) {
    lines.push_back("ERR ARG");
    return lines;
  }
  int idx = find_rifle(args[3]);
  if (idx < 0) {
    lines.push_back("ERR RIFLE");
    return lines;
  }
  if (!in_bounds(state, x, y)) {
    lines.push_back("ERR BOUNDS");
    return lines;
  }
  if (find_unit(state, args[0]) != NULL) {
    lines.push_back("ERR DUP_ID");
    return lines;
  }
  if (tile_taken(state, x, y)) {
    lines.push_back("ERR OCCUPIED");
    return lines;
  }
  if (at_capacity(state)) {
    lines.push_back("ERR CAPACITY");
    return lines;
  }
  const Rifle& rifle = RIFLES[idx];
  if (state.credits < rifle.cost) {
    lines.push_back("ERR CREDITS");
    return lines;
  }
  state.credits -= rifle.cost;
  Unit unit;
  unit.id = args[0];
  unit.x = x;
  unit.y = y;
  unit.rifle_idx = idx;
  unit.power = rifle.power;
  unit.reach = rifle.reach;
  unit.acc = rifle.acc;
  unit.level = 1;
  unit.kills = 0;
  unit.shots = 0;
  unit.hits = 0;
  unit.seed = static_cast<int>(state.units.size()) + 1;
  state.units.push_back(unit);
  char buf[160];
  snprintf(buf, sizeof(buf), "OK DEPLOY %s RIFLE=%s POWER=%d RANGE=%d CREDITS=%d",
           unit.id.c_str(), rifle.name.c_str(), rifle.power, rifle.reach, state.credits);
  lines.push_back(std::string(buf));
  return lines;
}

std::vector<std::string> cmd_upgrade(State& state, const std::vector<std::string>& args) {
  std::vector<std::string> lines;
  if (!state.inited) {
    lines.push_back("ERR NO_INIT");
    return lines;
  }
  if (args.size() != 1) {
    lines.push_back("ERR SYNTAX");
    return lines;
  }
  Unit *unit = find_unit(state, args[0]);
  if (unit == NULL) {
    lines.push_back("ERR NO_UNIT");
    return lines;
  }
  if (unit->level >= MAX_LEVEL) {
    lines.push_back("ERR MAX_LEVEL");
    return lines;
  }
  int cost = 50 + 40 * unit->level;
  if (state.credits < cost) {
    lines.push_back("ERR CREDITS");
    return lines;
  }
  state.credits -= cost;
  unit->level += 1;
  unit->power += 1;
  char buf[128];
  snprintf(buf, sizeof(buf), "OK UPGRADE %s POWER=%d LEVEL=%d CREDITS=%d",
           unit->id.c_str(), unit->power, unit->level, state.credits);
  lines.push_back(std::string(buf));
  return lines;
}

std::vector<std::string> cmd_retire(State& state, const std::vector<std::string>& args) {
  std::vector<std::string> lines;
  if (!state.inited) {
    lines.push_back("ERR NO_INIT");
    return lines;
  }
  if (args.size() != 1) {
    lines.push_back("ERR SYNTAX");
    return lines;
  }
  Unit *unit = find_unit(state, args[0]);
  if (unit == NULL) {
    lines.push_back("ERR NO_UNIT");
    return lines;
  }
  std::string uid = unit->id;
  std::vector<Unit> kept;
  for (size_t i = 0; i < state.units.size(); i += 1) {
    if (state.units[i].id != uid) {
      kept.push_back(state.units[i]);
    }
  }
  state.units = kept;
  char buf[128];
  snprintf(buf, sizeof(buf), "OK RETIRE %s UNITS=%d CREDITS=%d",
           uid.c_str(), static_cast<int>(state.units.size()), state.credits);
  lines.push_back(std::string(buf));
  return lines;
}

void spawn_enemy(State& state) {
  if (static_cast<int>(state.enemies.size()) >= MAX_ENEMIES) {
    return;
  }
  int s = state.spawn_index;
  state.spawn_index = s + 1;
  int side = s % 4;
  int x = 0;
  int y = 0;
  if (side == 0) {
    x = state.w - 1;
    y = (s * 7 + 3) % state.h;
  } else if (side == 1) {
    x = (s * 5 + 1) % state.w;
    y = state.h - 1;
  } else if (side == 2) {
    x = 0;
    y = (s * 7 + 3) % state.h;
  } else {
    x = (s * 5 + 1) % state.w;
    y = 0;
  }
  int hp = 1 + s / 10;
  if (hp > 6) {
    hp = 6;
  }
  Enemy enemy;
  enemy.id = state.next_enemy;
  enemy.x = x;
  enemy.y = y;
  enemy.hp = hp;
  enemy.max_hp = hp;
  state.next_enemy += 1;
  state.enemies.push_back(enemy);
}

int resolve_fire(State& state) {
  int total_kills = 0;
  for (size_t i = 0; i < state.units.size(); i += 1) {
    Unit& unit = state.units[i];
    Enemy *target = select_target(state, unit);
    if (target == NULL) {
      continue;
    }
    unit.shots += 1;
    state.shots += 1;
    int roll = (state.tick * 37 + unit.seed * 101 + target->id * 13 + unit.shots * 7) % 10000;
    if (roll < unit.acc) {
      unit.hits += 1;
      state.hits += 1;
      target->hp -= unit.power;
      if (target->hp <= 0) {
        int tid = target->id;
        int reward = 5 + target->max_hp * 2;
        unit.kills += 1;
        state.kills += 1;
        total_kills += 1;
        state.credits += reward;
        for (size_t j = 0; j < state.enemies.size(); j += 1) {
          if (state.enemies[j].id == tid) {
            state.enemies.erase(state.enemies.begin() + static_cast<long>(j));
            break;
          }
        }
      }
    }
  }
  return total_kills;
}

int advance_enemies(State& state) {
  int leaks = 0;
  std::vector<Enemy> remain;
  for (size_t i = 0; i < state.enemies.size(); i += 1) {
    Enemy enemy = state.enemies[i];
    if (enemy.x > 0) {
      enemy.x -= 1;
    } else if (enemy.y > 0) {
      enemy.y -= 1;
    }
    if (enemy.x == 0 && enemy.y == 0) {
      leaks += 1;
      state.base_hp -= enemy.hp;
      if (state.base_hp < 0) {
        state.base_hp = 0;
      }
    } else {
      remain.push_back(enemy);
    }
  }
  state.enemies = remain;
  state.leaks += leaks;
  return leaks;
}

std::vector<std::string> cmd_step(State& state, const std::vector<std::string>& args) {
  std::vector<std::string> lines;
  if (!state.inited) {
    lines.push_back("ERR NO_INIT");
    return lines;
  }
  if (args.size() != 1) {
    lines.push_back("ERR SYNTAX");
    return lines;
  }
  int n = 0;
  if (!parse_integer(args[0], n)) {
    lines.push_back("ERR ARG");
    return lines;
  }
  if (n < 1 || n > 50) {
    lines.push_back("ERR ARG");
    return lines;
  }
  if (state.base_hp <= 0) {
    lines.push_back("ERR BASE_DESTROYED");
    return lines;
  }
  int kills = 0;
  int leaks = 0;
  for (int i = 0; i < n; i += 1) {
    state.tick += 1;
    spawn_enemy(state);
    kills += resolve_fire(state);
    leaks += advance_enemies(state);
    if (state.base_hp <= 0) {
      break;
    }
  }
  char buf[160];
  snprintf(buf, sizeof(buf),
           "OK STEP TICK=%d KILLS=%d LEAKS=%d BASE=%d CREDITS=%d ALIVE=%d",
           state.tick, kills, leaks, state.base_hp, state.credits,
           static_cast<int>(state.enemies.size()));
  lines.push_back(std::string(buf));
  return lines;
}
