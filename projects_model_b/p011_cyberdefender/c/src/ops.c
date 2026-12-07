#include "common.h"

static const char *kRegisterKeys[] = {"id", "severity", "confidence", "source"};
static const char *kUpdateKeys[] = {"status", "severity", "confidence", "source"};

StatusCode ops_register(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                        int start, int end, LineSink *sink) {
  PairList pairs;
  StatusCode status = lex_parse_pairs(tokens, start, end, kRegisterKeys, 4, &pairs);
  if (status != ST_OK) {
    return status;
  }
  static const char *required[] = {"id", "severity", "confidence", "source"};
  status = lex_require(&pairs, required, 4);
  if (status != ST_OK) {
    return status;
  }
  char id[16];
  status = lex_parse_id(lex_find(&pairs, "id"), id);
  if (status != ST_OK) {
    return status;
  }
  int64_t severity = 0;
  int64_t confidence = 0;
  status = lex_parse_uint(lex_find(&pairs, "severity"), 1, 5, &severity);
  if (status != ST_OK) {
    return status;
  }
  status = lex_parse_uint(lex_find(&pairs, "confidence"), 0, 10000, &confidence);
  if (status != ST_OK) {
    return status;
  }
  char source[32];
  status = lex_parse_source(lex_find(&pairs, "source"), source);
  if (status != ST_OK) {
    return status;
  }
  if (reg_has(&engine->registry, id)) {
    return ST_EXISTS;
  }
  Threat threat;
  status = dom_make_threat(id, (int)severity, (int)confidence, source, &threat);
  if (status != ST_OK) {
    return status;
  }
  status = reg_add(&engine->registry, &threat);
  if (status != ST_OK) {
    return status;
  }
  snprintf(sink->lines[sink->count], MAX_LINE,
           "OK REGISTERED id=%s risk=%" PRId64 " status=%s",
           id, dom_risk(&threat), threat.status);
  sink->count++;
  if (dom_should_alert(&threat)) {
    dom_alert_line(&threat, sink->lines[sink->count]);
    sink->count++;
  }
  return ST_OK;
}

StatusCode ops_update(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                      int start, int end, LineSink *sink) {
  if (start >= end) {
    return ST_BAD_ARG;
  }
  char id[16];
  StatusCode status = lex_parse_id(tokens[start], id);
  if (status != ST_OK) {
    return status;
  }
  PairList pairs;
  status = lex_parse_pairs(tokens, start + 1, end, kUpdateKeys, 4, &pairs);
  if (status != ST_OK) {
    return status;
  }
  if (pairs.count == 0) {
    return ST_BAD_ARG;
  }
  Threat *found = reg_get(&engine->registry, id);
  if (found == NULL) {
    return ST_NOT_FOUND;
  }
  Threat old = *found;
  Threat fresh = old;
  const char *value = lex_find(&pairs, "status");
  if (value != NULL) {
    char wanted[10];
    status = dom_parse_status(value, wanted);
    if (status != ST_OK) {
      return status;
    }
    if (!dom_transition_allowed(old.status, wanted)) {
      return ST_TRANSITION;
    }
    snprintf(fresh.status, sizeof fresh.status, "%s", wanted);
  }
  int64_t parsed = 0;
  value = lex_find(&pairs, "severity");
  if (value != NULL) {
    status = lex_parse_uint(value, 1, 5, &parsed);
    if (status != ST_OK) {
      return status;
    }
    fresh.severity = (int)parsed;
  }
  value = lex_find(&pairs, "confidence");
  if (value != NULL) {
    status = lex_parse_uint(value, 0, 10000, &parsed);
    if (status != ST_OK) {
      return status;
    }
    fresh.confidence = (int)parsed;
  }
  value = lex_find(&pairs, "source");
  if (value != NULL) {
    status = lex_parse_source(value, fresh.source);
    if (status != ST_OK) {
      return status;
    }
  }
  bool unchanged = strcmp(fresh.status, old.status) == 0 &&
                   fresh.severity == old.severity &&
                   fresh.confidence == old.confidence &&
                   strcmp(fresh.source, old.source) == 0;
  if (unchanged) {
    snprintf(sink->lines[sink->count], MAX_LINE,
             "OK UNCHANGED id=%s risk=%" PRId64 " status=%s revision=%" PRId64,
             id, dom_risk(&fresh), fresh.status, old.revision);
    sink->count++;
    return ST_OK;
  }
  status = jrn_record_restore(&engine->journal, &old);
  if (status != ST_OK) {
    return status;
  }
  fresh.revision = old.revision + 1;
  status = reg_put(&engine->registry, &fresh);
  if (status != ST_OK) {
    return status;
  }
  snprintf(sink->lines[sink->count], MAX_LINE,
           "OK UPDATED id=%s risk=%" PRId64 " status=%s revision=%" PRId64,
           id, dom_risk(&fresh), fresh.status, fresh.revision);
  sink->count++;
  if (dom_should_alert(&fresh)) {
    dom_alert_line(&fresh, sink->lines[sink->count]);
    sink->count++;
  }
  return ST_OK;
}

StatusCode ops_remove(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                      int start, int end, LineSink *sink) {
  if (start >= end) {
    return ST_BAD_ARG;
  }
  if (end - start > 1) {
    return ST_SYNTAX;
  }
  char id[16];
  StatusCode status = lex_parse_id(tokens[start], id);
  if (status != ST_OK) {
    return status;
  }
  Threat *found = reg_get(&engine->registry, id);
  if (found == NULL) {
    return ST_NOT_FOUND;
  }
  status = jrn_record_delete(&engine->journal, found);
  if (status != ST_OK) {
    return status;
  }
  (void)reg_remove(&engine->registry, id);
  snprintf(sink->lines[sink->count], MAX_LINE, "OK REMOVED id=%s", id);
  sink->count++;
  return ST_OK;
}

StatusCode ops_rollback(Engine *engine, char tokens[][MAX_TOKEN_LEN],
                        int start, int end, LineSink *sink) {
  if (end - start > 1) {
    return ST_SYNTAX;
  }
  int64_t steps = 1;
  if (start < end) {
    StatusCode status = lex_parse_uint(tokens[start], 1, 50, &steps);
    if (status != ST_OK) {
      return status;
    }
  }
  if (jrn_depth(&engine->journal) == 0) {
    return ST_EMPTY;
  }
  int applied = 0;
  int remaining = 0;
  (void)jrn_rollback(&engine->journal, &engine->registry, (int)steps,
                     &applied, &remaining);
  snprintf(sink->lines[sink->count], MAX_LINE,
           "OK ROLLBACK applied=%d remaining=%d", applied, remaining);
  sink->count++;
  return ST_OK;
}
