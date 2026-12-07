#include "common.h"

static void capture_frame(OperationEngine *engine, Frame *frame) {
  reg_snapshot(engine->reg, frame);
  frame->empire = engine->empire;
}

StatusCode ops_init(OperationEngine *engine, const FieldMap *fields, LineBuffer *out) {
  int64_t regions = 0, gold = 0, troops = 0, capacity = 0;
  StatusCode status = lex_int(fields, "regions", -1, 1, MAX_REGIONS, &regions);
  if (status != ST_OK) return status;
  status = lex_int(fields, "gold", -1, 0, MAX_GOLD, &gold);
  if (status != ST_OK) return status;
  status = lex_int(fields, "troops", -1, 0, MAX_TROOPS, &troops);
  if (status != ST_OK) return status;
  int64_t fallback = troops > 10000 ? troops : 10000;
  status = lex_int(fields, "capacity", fallback, 1, MAX_TROOPS, &capacity);
  if (status != ST_OK) return status;
  if (capacity < troops) return ST_RANGE;
  reg_reset(engine->reg, (int)regions);
  engine->empire.gold = gold;
  engine->empire.troops = troops;
  engine->empire.capacity = capacity;
  engine->empire.turn = 0;
  engine->empire.captured = 0;
  jrn_clear(engine->log);
  engine->ready = true;
  char line[LINE_LEN];
  snprintf(line, sizeof(line), "INIT REGIONS=%" PRId64 " GOLD=%" PRId64
           " TROOPS=%" PRId64 " CAPACITY=%" PRId64,
           regions, gold, troops, capacity);
  lb_add(out, line);
  return ST_OK;
}

StatusCode ops_march(OperationEngine *engine, const FieldMap *fields, LineBuffer *out) {
  if (!engine->ready) return ST_NO_INIT;
  int64_t region = 0, committed = 0;
  StatusCode status = lex_int(fields, "region", -1, 1, MAX_REGIONS, &region);
  if (status != ST_OK) return status;
  status = lex_int(fields, "troops", -1, 1, MAX_TROOPS, &committed);
  if (status != ST_OK) return status;
  if (committed > engine->empire.troops) return ST_TROOPS;
  Territory *target = reg_get(engine->reg, (int)region);
  if (target == NULL) return ST_NOT_FOUND;
  if (target->owner == 1) return ST_OWNED;
  Frame frame;
  capture_frame(engine, &frame);
  jrn_record(engine->log, &frame);
  int64_t attack = committed * 100;
  int64_t defense = dom_power(target);
  int64_t lost = 0;
  int64_t spoils = 0;
  const char *result = "repelled";
  if (attack > defense) {
    lost = defense / 100 + 1;
    if (lost > committed) lost = committed;
    spoils = target->value * 2;
    target->owner = 1;
    engine->empire.gold += spoils;
    engine->empire.captured += 1;
    result = "captured";
  } else {
    lost = committed / 2 + 1;
    if (lost > committed) lost = committed;
  }
  engine->empire.troops -= lost;
  engine->empire.turn += 1;
  char line[LINE_LEN];
  snprintf(line, sizeof(line), "MARCH RESULT=%s REGION=%" PRId64 " LOST=%" PRId64
           " GAIN=%" PRId64 " TROOPS=%" PRId64 " GOLD=%" PRId64,
           result, region, lost, spoils, engine->empire.troops, engine->empire.gold);
  lb_add(out, line);
  return ST_OK;
}

StatusCode ops_recruit(OperationEngine *engine, const FieldMap *fields, LineBuffer *out) {
  if (!engine->ready) return ST_NO_INIT;
  int64_t amount = 0;
  StatusCode status = lex_int(fields, "troops", -1, 1, MAX_TROOPS, &amount);
  if (status != ST_OK) return status;
  if (amount > engine->empire.capacity - engine->empire.troops) return ST_CAPACITY;
  int64_t cost = amount * RECRUIT_COST;
  if (cost > engine->empire.gold) return ST_GOLD;
  Frame frame;
  capture_frame(engine, &frame);
  jrn_record(engine->log, &frame);
  engine->empire.troops += amount;
  engine->empire.gold -= cost;
  engine->empire.turn += 1;
  char line[LINE_LEN];
  snprintf(line, sizeof(line), "RECRUIT ADDED=%" PRId64 " COST=%" PRId64
           " TROOPS=%" PRId64 " GOLD=%" PRId64,
           amount, cost, engine->empire.troops, engine->empire.gold);
  lb_add(out, line);
  return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const FieldMap *fields, LineBuffer *out) {
  if (!engine->ready) return ST_NO_INIT;
  int64_t steps = 0;
  StatusCode status = lex_int(fields, "steps", -1, 1, MAX_FRAMES, &steps);
  if (status != ST_OK) return status;
  Frame frame;
  status = jrn_rewind(engine->log, (int)steps, &frame);
  if (status != ST_OK) return status;
  reg_restore(engine->reg, &frame);
  engine->empire = frame.empire;
  char line[LINE_LEN];
  snprintf(line, sizeof(line), "ROLLBACK STEPS=%" PRId64 " TURN=%" PRId64
           " GOLD=%" PRId64 " TROOPS=%" PRId64 " TERRITORIES=%d",
           steps, engine->empire.turn, engine->empire.gold, engine->empire.troops,
           reg_count(engine->reg));
  lb_add(out, line);
  return ST_OK;
}
