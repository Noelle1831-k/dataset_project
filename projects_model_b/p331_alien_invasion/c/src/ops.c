#include "common.h"

void ops_initialize(Engine *engine, const char *base, int difficulty) {
  memset(&engine->state, 0, sizeof(engine->state));
  snprintf(engine->state.base, sizeof(engine->state.base), "%s", base);
  engine->state.difficulty = difficulty;
  engine->state.initialized = true;
  reg_reset(&engine->state.registry);
  jrn_clear(&engine->journal);
}

OpsResult ops_deploy(Engine *engine, char sector, const char *type, int64_t power) {
  OpsResult result;
  memset(&result, 0, sizeof(result));
  if (!jrn_record(&engine->journal, &engine->state)) {
    snprintf(result.error, sizeof(result.error), "ERR JOURNAL_FULL"); return result;
  }
  engine->state.revision++;
  Alien *alien = reg_add(&engine->state.registry, sector, type, power, engine->state.difficulty);
  if (!alien) { snprintf(result.error, sizeof(result.error), "ERR CAPACITY"); return result; }
  result.ok = true; result.alien = alien; result.revision = engine->state.revision;
  return result;
}

OpsResult ops_strike(Engine *engine, int id, const char *weapon) {
  OpsResult result;
  memset(&result, 0, sizeof(result));
  Alien *alien = reg_find(&engine->state.registry, id);
  if (!alien) { snprintf(result.error, sizeof(result.error), "ERR NOT_FOUND id=%d", id); return result; }
  if (strcmp(alien->status, "active") != 0) {
    snprintf(result.error, sizeof(result.error), "ERR ALREADY_DOWN id=%d", id); return result;
  }
  if (!jrn_record(&engine->journal, &engine->state)) {
    snprintf(result.error, sizeof(result.error), "ERR JOURNAL_FULL"); return result;
  }
  engine->state.revision++;
  result.damage = dom_damage(alien->type, weapon, engine->state.difficulty);
  alien->hp -= result.damage;
  if (alien->hp < 0) alien->hp = 0;
  if (alien->hp == 0) {
    snprintf(alien->status, sizeof(alien->status), "down");
    result.gain = alien->reward;
    engine->state.score += result.gain;
  }
  result.ok = true; result.alien = alien; result.total = engine->state.score;
  result.revision = engine->state.revision;
  return result;
}

RollbackResult ops_rollback(Engine *engine, int steps) {
  RollbackResult result;
  memset(&result, 0, sizeof(result));
  int available = jrn_available(&engine->journal);
  if (steps > available) {
    snprintf(result.error, sizeof(result.error),
      "ERR BAD_ROLLBACK steps=%d available=%d", steps, available);
    return result;
  }
  State restored;
  if (!jrn_rollback(&engine->journal, steps, &restored)) {
    snprintf(result.error, sizeof(result.error), "ERR BAD_ROLLBACK steps=%d", steps); return result;
  }
  engine->state = restored;
  result.ok = true; result.revision = engine->state.revision;
  result.active = reg_active_count(&engine->state.registry);
  result.total = engine->state.registry.count; result.score = engine->state.score;
  return result;
}
