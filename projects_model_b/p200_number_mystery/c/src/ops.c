#include "common.h"

static void ops_record(Engine *engine, const char *action)
{
  Snapshot snapshot;
  reg_snapshot(&engine->registry, engine->passes, action, &snapshot);
  jrn_push(&engine->journal, &snapshot);
}

StatusCode ops_init(Engine *engine, int64_t level, const char *mode)
{
  char canonical[8];
  if (level < 1 || level > 5 || !dom_mode(mode, canonical)) {
    return ST_BOUNDS;
  }
  reg_clear(&engine->registry);
  jrn_clear(&engine->journal);
  engine->initialized = true;
  engine->level = level;
  memcpy(engine->mode, canonical, strlen(canonical) + 1);
  engine->target = dom_target(level);
  engine->passes = 0;
  engine->revision = 1;
  return ST_OK;
}

StatusCode ops_add(Engine *engine, int64_t value, Entry *created)
{
  if (!engine->initialized) {
    return ST_STATE;
  }
  if (value < -9999 || value > 9999) {
    return ST_BOUNDS;
  }
  ops_record(engine, "ADD");
  Entry *entity = reg_add(&engine->registry, value);
  if (entity == NULL) {
    Snapshot discarded;
    jrn_pop(&engine->journal, &discarded);
    return ST_FULL;
  }
  engine->revision++;
  *created = *entity;
  return ST_OK;
}

StatusCode ops_step(Engine *engine, int64_t n, StepReport *report)
{
  if (!engine->initialized) {
    return ST_STATE;
  }
  if (engine->registry.count == 0) {
    return ST_EMPTY;
  }
  ops_record(engine, "STEP");
  for (int i = 0; i < engine->registry.count; i++) {
    Entry *entry = &engine->registry.entries[i];
    entry->value = dom_apply_rule(entry->value, engine->level, engine->mode);
  }
  engine->passes += n;
  engine->revision++;
  report->n = n;
  report->passes = engine->passes;
  report->count = engine->registry.count;
  report->matched = reg_value_count(&engine->registry, engine->target);
  report->sum = reg_total(&engine->registry);
  return ST_OK;
}

StatusCode ops_undo(Engine *engine, int64_t n, UndoReport *report)
{
  if (!engine->initialized) {
    return ST_STATE;
  }
  if (jrn_count(&engine->journal) == 0) {
    return ST_EMPTY;
  }
  int64_t actual = 0;
  while (actual < n) {
    Snapshot snapshot;
    if (!jrn_pop(&engine->journal, &snapshot)) {
      break;
    }
    reg_restore(&engine->registry, &snapshot);
    engine->passes = snapshot.passes;
    actual++;
  }
  engine->revision++;
  report->n = actual;
  report->count = engine->registry.count;
  report->passes = engine->passes;
  report->revision = engine->revision;
  return ST_OK;
}

bool ops_alert(const Engine *engine, int64_t matched, int64_t count)
{
  (void)engine;
  return count > 0 && matched >= (count + 1) / 2;
}
