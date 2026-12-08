#include "common.h"

static const char *const k_register_keys[5] = {"id", "channel", "severity", "confidence", "bytes"};
static const char *const k_update_keys[4] = {"id", "severity", "confidence", "bytes"};
static const char *const k_contain_keys[2] = {"id", "mode"};
static const char *const k_filter_keys[6] = {"channel", "status", "min_score", "max_score", "sort", "limit"};
static const char *const k_inspect_keys[1] = {"id"};
static const char *const k_rollback_keys[1] = {"steps"};
static const char *const k_report_keys[1] = {"channel"};

static Entity g_snapshot[REG_MAX_ENTITIES];
static Entity g_restore[REG_MAX_ENTITIES];
static Entity *g_selected[REG_MAX_ENTITIES];

static const char *field_value(const Field *fields, int count, const char *key) {
  for (int i = 0; i < count; ++i) {
    if (strcmp(fields[i].key, key) == 0) {
      return fields[i].value;
    }
  }
  return NULL;
}

static StatusCode guard_fields(const Field *fields, int count,
                              const char *const *allowed, int allowed_count) {
  for (int i = 0; i < count; ++i) {
    bool known = false;
    for (int k = 0; k < allowed_count; ++k) {
      if (strcmp(fields[i].key, allowed[k]) == 0) {
        known = true;
        break;
      }
    }
    if (!known) {
      return ST_UNKNOWN_FIELD;
    }
  }
  return ST_OK;
}

static StatusCode read_id(const Field *fields, int count, char *out) {
  const char *raw = field_value(fields, count, "id");
  if (raw == NULL) {
    return ST_MISSING_FIELD;
  }
  return lex_id(raw, out, ID_MAX_LEN + 1);
}

static StatusCode read_int_field(const Field *fields, int count, const char *key,
                                int64_t low, int64_t high, int64_t *out) {
  const char *raw = field_value(fields, count, key);
  if (raw == NULL) {
    return ST_MISSING_FIELD;
  }
  return lex_int(raw, low, high, out);
}

static StatusCode read_enum_field(const Field *fields, int count, const char *key,
                                 const char *const *allowed, int allowed_count,
                                 char *out, size_t cap) {
  const char *raw = field_value(fields, count, key);
  if (raw == NULL) {
    return ST_MISSING_FIELD;
  }
  return lex_enum(raw, allowed, allowed_count, out, cap);
}

static void reply_error(Reply *reply, StatusCode status) {
  snprintf(reply->lines[0], REPLY_MAX_LINE, "%s", lex_error(status));
  reply->count = 1;
}

static void reply_push(Reply *reply, const char *line) {
  if (reply->count < REPLY_MAX_LINES) {
    snprintf(reply->lines[reply->count], REPLY_MAX_LINE, "%s", line);
    reply->count += 1;
  }
}

static void ops_create(OperationEngine *engine, const Field *fields, int count, Reply *reply) {
  StatusCode status;
  char id[ID_MAX_LEN + 1];
  char channel[5];
  char line[REPLY_MAX_LINE];
  int64_t severity = 0;
  int64_t confidence = 0;
  int64_t nbytes = 0;
  int auto_flag = 0;
  int64_t score;
  Entity entity;

  status = guard_fields(fields, count, k_register_keys, 5);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  status = read_id(fields, count, id);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  if (reg_has(&engine->registry, id)) {
    reply_error(reply, ST_DUPLICATE);
    return;
  }
  status = read_enum_field(fields, count, "channel", k_channels, 3, channel, sizeof(channel));
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  status = read_int_field(fields, count, "severity", 0, 100, &severity);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  status = read_int_field(fields, count, "confidence", 0, 10000, &confidence);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  if (field_value(fields, count, "bytes") != NULL) {
    status = lex_int(field_value(fields, count, "bytes"), 0, 1000000000, &nbytes);
    if (status != ST_OK) {
      reply_error(reply, ST_BAD_ARG);
      return;
    }
  }
  status = dom_make(id, channel, severity, confidence, nbytes, &entity);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  score = dom_score(&entity);
  dom_auto(score, &entity, &auto_flag);
  {
    int saved = 0;
    reg_snapshot(&engine->registry, g_snapshot, &saved);
    jrn_record(engine->journal, g_snapshot, saved);
  }
  reg_add(&engine->registry, &entity);
  if (auto_flag == 1) {
    reg_note_auto(&engine->registry);
  }
  snprintf(line, sizeof(line), "OK REGISTER id=%s score=%" PRId64 " status=%s auto=%d",
           entity.id, score, entity.status, auto_flag);
  reply_push(reply, line);
}

static void ops_update(OperationEngine *engine, const Field *fields, int count, Reply *reply) {
  StatusCode status;
  char id[ID_MAX_LEN + 1];
  char line[REPLY_MAX_LINE];
  Entity *entity;
  int64_t severity;
  int64_t confidence;
  int64_t nbytes;
  int64_t score;
  int auto_flag = 0;
  bool has_severity = field_value(fields, count, "severity") != NULL;
  bool has_confidence = field_value(fields, count, "confidence") != NULL;
  bool has_bytes = field_value(fields, count, "bytes") != NULL;
  int saved = 0;

  status = guard_fields(fields, count, k_update_keys, 4);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  status = read_id(fields, count, id);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  entity = reg_get(&engine->registry, id);
  if (entity == NULL) {
    reply_error(reply, ST_NOT_FOUND);
    return;
  }
  if (!has_severity && !has_confidence && !has_bytes) {
    reply_error(reply, ST_MISSING_FIELD);
    return;
  }
  severity = entity->severity;
  confidence = entity->confidence;
  nbytes = entity->nbytes;
  if (has_severity && lex_int(field_value(fields, count, "severity"), 0, 100, &severity) != ST_OK) {
    reply_error(reply, ST_BAD_ARG);
    return;
  }
  if (has_confidence &&
      lex_int(field_value(fields, count, "confidence"), 0, 10000, &confidence) != ST_OK) {
    reply_error(reply, ST_BAD_ARG);
    return;
  }
  if (has_bytes && lex_int(field_value(fields, count, "bytes"), 0, 1000000000, &nbytes) != ST_OK) {
    reply_error(reply, ST_BAD_ARG);
    return;
  }
  reg_snapshot(&engine->registry, g_snapshot, &saved);
  jrn_record(engine->journal, g_snapshot, saved);
  entity->severity = severity;
  entity->confidence = confidence;
  entity->nbytes = nbytes;
  score = dom_score(entity);
  dom_auto(score, entity, &auto_flag);
  engine->registry.updates += 1;
  if (auto_flag == 1) {
    reg_note_auto(&engine->registry);
  }
  snprintf(line, sizeof(line), "OK UPDATE id=%s score=%" PRId64 " status=%s auto=%d",
           entity->id, score, entity->status, auto_flag);
  reply_push(reply, line);
}

static void ops_contain(OperationEngine *engine, const Field *fields, int count, Reply *reply) {
  StatusCode status;
  char id[ID_MAX_LEN + 1];
  char mode[LEX_MAX_VALUE];
  char line[REPLY_MAX_LINE];
  const char *wanted;
  Entity *entity;
  int64_t score;
  int saved = 0;

  status = guard_fields(fields, count, k_contain_keys, 2);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  status = read_id(fields, count, id);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  entity = reg_get(&engine->registry, id);
  if (entity == NULL) {
    reply_error(reply, ST_NOT_FOUND);
    return;
  }
  status = read_enum_field(fields, count, "mode", k_modes, 3, mode, sizeof(mode));
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  wanted = dom_target(mode);
  score = dom_score(entity);
  if (score < dom_floor(wanted)) {
    reply_error(reply, ST_POLICY);
    return;
  }
  if (strcmp(entity->status, wanted) == 0) {
    reply_error(reply, ST_CONFLICT);
    return;
  }
  reg_snapshot(&engine->registry, g_snapshot, &saved);
  jrn_record(engine->journal, g_snapshot, saved);
  snprintf(entity->status, sizeof(entity->status), "%s", wanted);
  snprintf(line, sizeof(line), "OK CONTAIN id=%s status=%s score=%" PRId64,
           entity->id, wanted, score);
  reply_push(reply, line);
}

static void ops_inspect(OperationEngine *engine, const Field *fields, int count, Reply *reply) {
  StatusCode status;
  char id[ID_MAX_LEN + 1];
  char line[REPLY_MAX_LINE];
  Entity *entity;

  status = guard_fields(fields, count, k_inspect_keys, 1);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  status = read_id(fields, count, id);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  entity = reg_get(&engine->registry, id);
  if (entity == NULL) {
    reply_error(reply, ST_NOT_FOUND);
    return;
  }
  snprintf(line, sizeof(line),
           "OK INSPECT id=%s channel=%s severity=%" PRId64 " confidence=%" PRId64
           " score=%" PRId64 " status=%s bytes=%" PRId64,
           entity->id, entity->channel, entity->severity, entity->confidence,
           dom_score(entity), entity->status, entity->nbytes);
  reply_push(reply, line);
}

static void ops_rollback(OperationEngine *engine, const Field *fields, int count, Reply *reply) {
  StatusCode status;
  char line[REPLY_MAX_LINE];
  int64_t steps = 0;
  int restored = 0;

  status = guard_fields(fields, count, k_rollback_keys, 1);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  status = read_int_field(fields, count, "steps", 1, 64, &steps);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  if (!jrn_rollback(engine->journal, (int)steps, g_restore, &restored)) {
    reply_error(reply, ST_NO_HISTORY);
    return;
  }
  reg_restore(&engine->registry, g_restore, restored);
  snprintf(line, sizeof(line), "OK ROLLBACK steps=%" PRId64 " entities=%d",
           steps, engine->registry.count);
  reply_push(reply, line);
}

static void ops_filter(OperationEngine *engine, const Field *fields, int count, Reply *reply) {
  StatusCode status;
  SearchSpec spec;
  char token[LEX_MAX_VALUE];
  char line[REPLY_MAX_LINE];
  const char *raw;
  int picked;

  status = guard_fields(fields, count, k_filter_keys, 6);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  memset(&spec, 0, sizeof(spec));
  spec.min_score = 0;
  spec.max_score = 100;
  spec.sort = SORT_SCORE;
  raw = field_value(fields, count, "channel");
  if (raw != NULL) {
    if (lex_enum(raw, k_channels, 3, spec.channel, sizeof(spec.channel)) != ST_OK) {
      reply_error(reply, ST_BAD_ARG);
      return;
    }
    spec.has_channel = true;
  }
  raw = field_value(fields, count, "status");
  if (raw != NULL) {
    if (lex_enum(raw, k_statuses, 4, spec.status, sizeof(spec.status)) != ST_OK) {
      reply_error(reply, ST_BAD_ARG);
      return;
    }
    spec.has_status = true;
  }
  raw = field_value(fields, count, "min_score");
  if (raw != NULL && lex_int(raw, 0, 100, &spec.min_score) != ST_OK) {
    reply_error(reply, ST_BAD_ARG);
    return;
  }
  raw = field_value(fields, count, "max_score");
  if (raw != NULL && lex_int(raw, 0, 100, &spec.max_score) != ST_OK) {
    reply_error(reply, ST_BAD_ARG);
    return;
  }
  if (spec.min_score > spec.max_score) {
    reply_error(reply, ST_BAD_ARG);
    return;
  }
  raw = field_value(fields, count, "sort");
  if (raw != NULL) {
    if (lex_enum(raw, k_sorts, 3, token, sizeof(token)) != ST_OK) {
      reply_error(reply, ST_BAD_ARG);
      return;
    }
    if (strcmp(token, "ID") == 0) {
      spec.sort = SORT_ID;
    } else if (strcmp(token, "BYTES") == 0) {
      spec.sort = SORT_BYTES;
    } else {
      spec.sort = SORT_SCORE;
    }
  }
  raw = field_value(fields, count, "limit");
  if (raw != NULL && lex_int(raw, 0, 1000, &spec.limit) != ST_OK) {
    reply_error(reply, ST_BAD_ARG);
    return;
  }
  picked = srch_select(engine->registry.items, engine->registry.count, &spec,
                       g_selected, REG_MAX_ENTITIES);
  snprintf(line, sizeof(line), "OK FILTER count=%d", picked);
  reply_push(reply, line);
  for (int i = 0; i < picked; ++i) {
    Entity *entity = g_selected[i];
    snprintf(line, sizeof(line),
             "ROW id=%s channel=%s score=%" PRId64 " status=%s bytes=%" PRId64,
             entity->id, entity->channel, dom_score(entity), entity->status,
             entity->nbytes);
    reply_push(reply, line);
  }
}

static void ops_report(OperationEngine *engine, const Field *fields, int count, Reply *reply) {
  StatusCode status;
  char scope[5];
  char line[REPLY_MAX_LINE];
  const char *raw;
  int picked = 0;

  status = guard_fields(fields, count, k_report_keys, 1);
  if (status != ST_OK) {
    reply_error(reply, status);
    return;
  }
  snprintf(scope, sizeof(scope), "ALL");
  raw = field_value(fields, count, "channel");
  if (raw != NULL) {
    status = lex_enum(raw, k_channels, 3, scope, sizeof(scope));
    if (status != ST_OK) {
      reply_error(reply, status);
      return;
    }
  }
  for (int i = 0; i < engine->registry.count; ++i) {
    Entity *entity = &engine->registry.items[i];
    if (strcmp(scope, "ALL") == 0 || strcmp(entity->channel, scope) == 0) {
      g_selected[picked] = entity;
      picked += 1;
    }
  }
  met_report((const Entity *const *)g_selected, picked, scope, line, sizeof(line));
  reply_push(reply, line);
}

void ops_init(OperationEngine *engine, Journal *journal) {
  reg_init(&engine->registry);
  jrn_init(journal);
  engine->journal = journal;
}

void ops_handle(OperationEngine *engine, const char *command, const Field *fields,
                int field_count, Reply *reply) {
  reply->count = 0;
  if (strcmp(command, "REGISTER") == 0) {
    ops_create(engine, fields, field_count, reply);
  } else if (strcmp(command, "UPDATE") == 0) {
    ops_update(engine, fields, field_count, reply);
  } else if (strcmp(command, "CONTAIN") == 0) {
    ops_contain(engine, fields, field_count, reply);
  } else if (strcmp(command, "FILTER") == 0) {
    ops_filter(engine, fields, field_count, reply);
  } else if (strcmp(command, "INSPECT") == 0) {
    ops_inspect(engine, fields, field_count, reply);
  } else if (strcmp(command, "ROLLBACK") == 0) {
    ops_rollback(engine, fields, field_count, reply);
  } else if (strcmp(command, "REPORT") == 0) {
    ops_report(engine, fields, field_count, reply);
  } else {
    reply_error(reply, ST_UNKNOWN_COMMAND);
  }
}
