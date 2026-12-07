#include "common.h"

static const char *const UPDATE_KEYS[] = {
    "id", "kind", "x", "y", "w", "h", "layer", "tint"};

StatusCode engine_init(Engine *engine) {
  memset(&engine->registry, 0, sizeof(engine->registry));
  if (jrn_init(&engine->journal) != ST_OK) return ST_BAD_ARG;
  return ST_OK;
}

void engine_free(Engine *engine) {
  reg_free(&engine->registry);
  jrn_free(&engine->journal);
}

StatusCode ops_define(Engine *engine, const ArgMap *args, Text *out) {
  Shape shape;
  StatusCode status = dom_build(args, &shape);
  if (status != ST_OK) return status;
  status = reg_add(&engine->registry, &shape);
  if (status != ST_OK) return status;
  status = jrn_record(&engine->journal, &engine->registry, "DEFINE");
  if (status != ST_OK) return status;
  txt_appendf(out, "OK DEFINE id=%s area=%lld revision=%d",
              shape.id, dom_area(&shape), engine->journal.count - 1);
  return ST_OK;
}

StatusCode ops_update(Engine *engine, const ArgMap *args, Text *out) {
  Shape updated;
  const Shape *current;
  char ident[13];
  StatusCode status;
  status = lex_ensure_keys(args, UPDATE_KEYS, 8);
  if (status != ST_OK) return status;
  status = lex_id(args, ident, sizeof(ident));
  if (status != ST_OK) return status;
  current = reg_find(&engine->registry, ident);
  if (current == NULL) return lex_fail(ST_BAD_ARG, "NOT_FOUND");
  status = dom_merge(current, args, &updated);
  if (status != ST_OK) return status;
  status = reg_replace(&engine->registry, &updated);
  if (status != ST_OK) return status;
  status = jrn_record(&engine->journal, &engine->registry, "UPDATE");
  if (status != ST_OK) return status;
  txt_appendf(out, "OK UPDATE id=%s area=%lld revision=%d",
              updated.id, dom_area(&updated), engine->journal.count - 1);
  return ST_OK;
}

StatusCode ops_remove(Engine *engine, const ArgMap *args, Text *out) {
  static const char *const keys[] = {"id"};
  char ident[13];
  StatusCode status;
  status = lex_ensure_keys(args, keys, 1);
  if (status != ST_OK) return status;
  status = lex_id(args, ident, sizeof(ident));
  if (status != ST_OK) return status;
  status = reg_remove(&engine->registry, ident);
  if (status != ST_OK) return status;
  status = jrn_record(&engine->journal, &engine->registry, "REMOVE");
  if (status != ST_OK) return status;
  txt_appendf(out, "OK REMOVE id=%s revision=%d", ident, engine->journal.count - 1);
  return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const ArgMap *args, Text *out) {
  static const char *const keys[] = {"steps"};
  i64 steps;
  i64 revision;
  StatusCode status;
  status = lex_ensure_keys(args, keys, 1);
  if (status != ST_OK) return status;
  status = lex_int_req(args, "steps", 1, 10000, &steps);
  if (status != ST_OK) return status;
  status = jrn_rollback(&engine->journal, &engine->registry, steps, &revision);
  if (status != ST_OK) return status;
  txt_appendf(out, "OK ROLLBACK revision=%lld shapes=%d",
              (long long)revision, reg_count(&engine->registry));
  return ST_OK;
}
