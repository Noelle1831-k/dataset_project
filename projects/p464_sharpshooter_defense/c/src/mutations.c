#include "app.h"

static void remove_enemy_at(State *state, int index) {
  for (int i = index + 1; i < state->enemy_count; i += 1) {
    state->enemies[i - 1] = state->enemies[i];
  }
  if (state->enemy_count > 0) {
    state->enemy_count -= 1;
  }
}

void cmd_init(State *state, char **args, int argc, Lines *out) {
  if (argc != 4) {
    lines_put(out, "ERR SYNTAX");
    return;
  }
  int w = 0;
  int h = 0;
  int hp = 0;
  int credits = 0;
  bool ok = parse_integer(args[0], &w);
  ok = parse_integer(args[1], &h) && ok;
  ok = parse_integer(args[2], &hp) && ok;
  ok = parse_integer(args[3], &credits) && ok;
  if (!ok) {
    lines_put(out, "ERR ARG");
    return;
  }
  if (w < 1 || w > 40 || h < 1 || h > 40) {
    lines_put(out, "ERR BOUNDS");
    return;
  }
  if (hp < 1 || hp > 100000 || credits < 0 || credits > 1000000) {
    lines_put(out, "ERR ARG");
    return;
  }
  state_reset(state, w, h, hp, credits);
  lines_put(out, "OK INIT W=%d H=%d BASE=%d CREDITS=%d", w, h, hp, credits);
}

void cmd_deploy(State *state, char **args, int argc, Lines *out) {
  if (!state->inited) {
    lines_put(out, "ERR NO_INIT");
    return;
  }
  if (argc != 4) {
    lines_put(out, "ERR SYNTAX");
    return;
  }
  const char *uid = args[0];
  int x = 0;
  int y = 0;
  if (!valid_id(uid) || !parse_integer(args[1], &x) || !parse_integer(args[2], &y)) {
    lines_put(out, "ERR ARG");
    return;
  }
  int idx = find_rifle(args[3]);
  if (idx < 0) {
    lines_put(out, "ERR RIFLE");
    return;
  }
  if (!in_bounds(state, x, y)) {
    lines_put(out, "ERR BOUNDS");
    return;
  }
  if (find_unit(state, uid) != NULL) {
    lines_put(out, "ERR DUP_ID");
    return;
  }
  if (tile_taken(state, x, y)) {
    lines_put(out, "ERR OCCUPIED");
    return;
  }
  if (at_capacity(state)) {
    lines_put(out, "ERR CAPACITY");
    return;
  }
  const Rifle *rifle = &RIFLES[idx];
  if (state->credits < rifle->cost) {
    lines_put(out, "ERR CREDITS");
    return;
  }
  state->credits -= rifle->cost;
  Unit *unit = &state->units[state->unit_count];
  snprintf(unit->id, ID_CAP, "%s", uid);
  unit->x = x;
  unit->y = y;
  unit->rifle_idx = idx;
  unit->power = rifle->power;
  unit->reach = rifle->reach;
  unit->acc = rifle->acc;
  unit->level = 1;
  unit->kills = 0;
  unit->shots = 0;
  unit->hits = 0;
  unit->seed = state->unit_count + 1;
  state->unit_count += 1;
  lines_put(out, "OK DEPLOY %s RIFLE=%s POWER=%d RANGE=%d CREDITS=%d",
            unit->id, rifle->name, unit->power, unit->reach, state->credits);
}

void cmd_upgrade(State *state, char **args, int argc, Lines *out) {
  if (!state->inited) {
    lines_put(out, "ERR NO_INIT");
    return;
  }
  if (argc != 1) {
    lines_put(out, "ERR SYNTAX");
    return;
  }
  Unit *unit = find_unit(state, args[0]);
  if (unit == NULL) {
    lines_put(out, "ERR NO_UNIT");
    return;
  }
  if (unit->level >= MAX_LEVEL) {
    lines_put(out, "ERR MAX_LEVEL");
    return;
  }
  int cost = 50 + 40 * unit->level;
  if (state->credits < cost) {
    lines_put(out, "ERR CREDITS");
    return;
  }
  state->credits -= cost;
  unit->level += 1;
  unit->power += 1;
  lines_put(out, "OK UPGRADE %s POWER=%d LEVEL=%d CREDITS=%d",
            unit->id, unit->power, unit->level, state->credits);
}

void cmd_retire(State *state, char **args, int argc, Lines *out) {
  if (!state->inited) {
    lines_put(out, "ERR NO_INIT");
    return;
  }
  if (argc != 1) {
    lines_put(out, "ERR SYNTAX");
    return;
  }
  Unit *unit = find_unit(state, args[0]);
  if (unit == NULL) {
    lines_put(out, "ERR NO_UNIT");
    return;
  }
  char uid[ID_CAP];
  snprintf(uid, ID_CAP, "%s", unit->id);
  int index = (int)(unit - state->units);
  for (int i = index + 1; i < state->unit_count; i += 1) {
    state->units[i - 1] = state->units[i];
  }
  state->unit_count -= 1;
  lines_put(out, "OK RETIRE %s UNITS=%d CREDITS=%d",
            uid, state->unit_count, state->credits);
}

void spawn_enemy(State *state) {
  if (state->enemy_count >= MAX_ENEMIES) {
    return;
  }
  int s = state->spawn_index;
  state->spawn_index = s + 1;
  int side = s % 4;
  int x = 0;
  int y = 0;
  if (side == 0) {
    x = state->w - 1;
    y = (s * 7 + 3) % state->h;
  } else if (side == 1) {
    x = (s * 5 + 1) % state->w;
    y = state->h - 1;
  } else if (side == 2) {
    x = 0;
    y = (s * 7 + 3) % state->h;
  } else {
    x = (s * 5 + 1) % state->w;
    y = 0;
  }
  int hp = 1 + s / 10;
  if (hp > 6) {
    hp = 6;
  }
  Enemy *enemy = &state->enemies[state->enemy_count];
  enemy->id = state->next_enemy;
  enemy->x = x;
  enemy->y = y;
  enemy->hp = hp;
  enemy->max_hp = hp;
  state->next_enemy += 1;
  state->enemy_count += 1;
}

int resolve_fire(State *state) {
  int total_kills = 0;
  for (int i = 0; i < state->unit_count; i += 1) {
    Unit *unit = &state->units[i];
    Enemy *target = select_target(state, unit);
    if (target == NULL) {
      continue;
    }
    unit->shots += 1;
    state->shots += 1;
    int roll = (state->tick * 37 + unit->seed * 101 + target->id * 13 + unit->shots * 7) % 10000;
    if (roll < unit->acc) {
      unit->hits += 1;
      state->hits += 1;
      target->hp -= unit->power;
      if (target->hp <= 0) {
        int dead_id = target->id;
        int reward = 5 + target->max_hp * 2;
        unit->kills += 1;
        state->kills += 1;
        total_kills += 1;
        state->credits += reward;
        for (int j = 0; j < state->enemy_count; j += 1) {
          if (state->enemies[j].id == dead_id) {
            remove_enemy_at(state, j);
            break;
          }
        }
      }
    }
  }
  return total_kills;
}

int advance_enemies(State *state) {
  int leaks = 0;
  int write = 0;
  for (int i = 0; i < state->enemy_count; i += 1) {
    Enemy enemy = state->enemies[i];
    if (enemy.x > 0) {
      enemy.x -= 1;
    } else if (enemy.y > 0) {
      enemy.y -= 1;
    }
    if (enemy.x == 0 && enemy.y == 0) {
      leaks += 1;
      state->base_hp -= enemy.hp;
      if (state->base_hp < 0) {
        state->base_hp = 0;
      }
    } else {
      state->enemies[write] = enemy;
      write += 1;
    }
  }
  state->enemy_count = write;
  state->leaks += leaks;
  return leaks;
}

void cmd_step(State *state, char **args, int argc, Lines *out) {
  if (!state->inited) {
    lines_put(out, "ERR NO_INIT");
    return;
  }
  if (argc != 1) {
    lines_put(out, "ERR SYNTAX");
    return;
  }
  int n = 0;
  if (!parse_integer(args[0], &n)) {
    lines_put(out, "ERR ARG");
    return;
  }
  if (n < 1 || n > 50) {
    lines_put(out, "ERR ARG");
    return;
  }
  if (state->base_hp <= 0) {
    lines_put(out, "ERR BASE_DESTROYED");
    return;
  }
  int kills = 0;
  int leaks = 0;
  for (int step = 0; step < n; step += 1) {
    state->tick += 1;
    spawn_enemy(state);
    kills += resolve_fire(state);
    leaks += advance_enemies(state);
    if (state->base_hp <= 0) {
      break;
    }
  }
  lines_put(out, "OK STEP TICK=%d KILLS=%d LEAKS=%d BASE=%d CREDITS=%d ALIVE=%d",
            state->tick, kills, leaks, state->base_hp, state->credits,
            state->enemy_count);
}
