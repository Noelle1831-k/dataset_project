#include "common.h"

static void push(Result *result, const char *text) {
 if (result->count < RESULT_LINES) snprintf(result->lines[result->count++], LINE_LEN, "%s", text);
}
static void fail(Result *result, const char *text) { result->ok = false; snprintf(result->error, LINE_LEN, "%s", text); }

void ops_spawn(State *state, const char *ident, int hp, int armor, int lane, int speed, Result *result) {
 result->ok = true; result->count = 0;
 if (!dom_active(state)) { fail(result, "ERR STATE arena unavailable"); return; }
 Enemy enemy = dom_make(ident, hp, armor, lane, speed); char error[LINE_LEN];
 if (reg_add(state, &enemy, error) != ST_OK) { fail(result, error); return; }
 char text[LINE_LEN]; snprintf(text, LINE_LEN, "OK SPAWN id=%s hp=%d armor=%d lane=%d distance=%d", ident, hp, armor, lane, enemy.distance); push(result, text);
}

void ops_fire(State *state, const char *ident, int power, bool focus, Result *result) {
 result->ok = true; result->count = 0;
 if (!dom_active(state)) { fail(result, "ERR STATE arena unavailable"); return; }
 int index = reg_find(state, ident); if (index < 0) { char text[LINE_LEN]; snprintf(text, LINE_LEN, "ERR NOT_FOUND id=%s", ident); fail(result, text); return; }
 Enemy *enemy = &state->enemies[index]; ++state->shots;
 int damage = state->laser * 2 + power + (focus ? 4 : 0) - enemy->armor; char text[LINE_LEN];
 if (damage <= 0) { snprintf(text, LINE_LEN, "MISS id=%s damage=0 hp=%d", ident, enemy->hp); push(result, text); return; }
 ++state->hits; state->damage += damage < enemy->hp ? damage : enemy->hp; enemy->hp -= damage;
 if (enemy->hp > 0) { snprintf(text, LINE_LEN, "HIT id=%s damage=%d hp=%d", ident, damage, enemy->hp); push(result, text); return; }
 Enemy killed = *enemy; Enemy removed; reg_remove(state, ident, &removed); ++state->kills; ++state->salvage;
 state->score += killed.max_hp + killed.armor * 2 + killed.speed * 4; dom_apply_salvage(state);
 snprintf(text, LINE_LEN, "KILL id=%s damage=%d score=%d laser=%d shield=%d", ident, damage, state->score, state->laser, state->shield_level); push(result, text);
}

void ops_shield(State *state, const char *mode, int amount, Result *result) {
 result->ok = true; result->count = 0; char text[LINE_LEN];
 if (!dom_active(state)) { fail(result, "ERR STATE arena unavailable"); return; }
 if (strcmp(mode, "RAISE") == 0) { state->barrier += amount; if (state->barrier > 100) state->barrier = 100;
  snprintf(text, LINE_LEN, "OK SHIELD mode=RAISE barrier=%d", state->barrier); push(result, text); return; }
 if (strcmp(mode, "DEFLECT") == 0) { state->charges += amount; if (state->charges > 5) state->charges = 5;
  snprintf(text, LINE_LEN, "OK SHIELD mode=DEFLECT charges=%d", state->charges); push(result, text); return; }
 int room = 100 - state->hull, by_energy = state->barrier / 2, repaired = amount;
 if (repaired > by_energy) repaired = by_energy; if (repaired > room) repaired = room;
 if (repaired <= 0) { fail(result, "ERR RESOURCE recharge unavailable"); return; }
 state->barrier -= repaired * 2; state->hull += repaired;
 snprintf(text, LINE_LEN, "OK SHIELD mode=RECHARGE hull=%d barrier=%d repaired=%d", state->hull, state->barrier, repaired); push(result, text);
}

void ops_tick(State *state, int count, Result *result) {
 result->ok = true; result->count = 0; if (!dom_active(state)) { fail(result, "ERR STATE arena unavailable"); return; }
 int processed = 0, row_count = 0; Enemy rows[MAX_ENEMIES]; char text[LINE_LEN];
 while (processed < count && !state->game_over) {
  ++processed; ++state->tick; reg_ordered(state, rows, &row_count);
  for (int i = 0; i < row_count; ++i) { int index = reg_find(state, rows[i].ident); if (index >= 0) {
   Enemy *actual = &state->enemies[index]; actual->distance -= actual->speed; if (actual->distance < 0) actual->distance = 0; rows[i].distance = actual->distance; } }
  for (int i = 0; i < row_count; ++i) { if (rows[i].distance != 0) continue; Enemy hit = rows[i]; Enemy removed; reg_remove(state, hit.ident, &removed);
   if (state->charges > 0) { --state->charges; ++state->deflects; snprintf(text, LINE_LEN, "EVENT DEFLECT id=%s tick=%d", hit.ident, state->tick); push(result, text); continue; }
   int raw = state->difficulty + hit.armor + hit.speed, absorbed = dom_absorb(state, raw); ++state->breaches;
   state->score -= 10; if (state->score < 0) state->score = 0;
   snprintf(text, LINE_LEN, "EVENT BREACH id=%s damage=%d absorbed=%d hull=%d", hit.ident, raw, absorbed, state->hull); push(result, text); }
  state->barrier += state->shield_level; if (state->barrier > 100) state->barrier = 100;
  if (state->hull == 0) state->game_over = true;
 }
 snprintf(text, LINE_LEN, "OK TICK ticks=%d tick=%d hull=%d barrier=%d enemies=%d game=%s", processed, state->tick, state->hull, state->barrier, state->enemy_count, state->game_over ? "DOWN" : "ACTIVE"); push(result, text);
}
