#include "app.h"

static const char *rifle_name(const Unit *unit) {
  if (unit->rifle_idx < 0 || unit->rifle_idx >= 3) {
    return "NONE";
  }
  return RIFLES[unit->rifle_idx].name;
}

void query_lines(State *state, char **args, int argc, Lines *out) {
  if (!state->inited) {
    lines_put(out, "ERR NO_INIT");
    return;
  }
  if (argc != 1) {
    lines_put(out, "ERR SYNTAX");
    return;
  }
  const char *target = args[0];
  if (strcmp(target, "BASE") == 0) {
    lines_put(out, "BASE HP=%d MAX=%d CREDITS=%d TICK=%d",
              state->base_hp, state->base_max, state->credits, state->tick);
    return;
  }
  if (strcmp(target, "ARSENAL") == 0) {
    rifle_table_lines(out);
    return;
  }
  if (strcmp(target, "TICK") == 0) {
    lines_put(out, "TICK %d", state->tick);
    return;
  }
  if (strcmp(target, "ENEMIES") == 0) {
    lines_put(out, "ENEMIES %d", state->enemy_count);
    for (int i = 0; i < state->enemy_count; i += 1) {
      Enemy *enemy = &state->enemies[i];
      lines_put(out, "ENEMY %d HP=%d POS=%d,%d",
                enemy->id, enemy->hp, enemy->x, enemy->y);
    }
    return;
  }
  Unit *unit = find_unit(state, target);
  if (unit == NULL) {
    lines_put(out, "ERR NO_UNIT");
    return;
  }
  lines_put(out,
            "UNIT %s RIFLE=%s POWER=%d LEVEL=%d KILLS=%d SHOTS=%d HITS=%d ACC=%d POS=%d,%d",
            unit->id, rifle_name(unit), unit->power, unit->level, unit->kills,
            unit->shots, unit->hits, acc_bps(unit), unit->x, unit->y);
}
