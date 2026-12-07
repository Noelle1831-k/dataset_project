#include "common.h"

void ops_init(Engine *engine) {
  reg_init(&engine->registry);
  jrn_init(&engine->journal);
}

static const char *const ADD_ALLOWED[] = {"id", "label", "color", "weight", NULL};
static const char *const ADD_REQUIRED[] = {"id", "label", NULL};
static const char *const LINK_ALLOWED[] = {"src", "dst", "label", "weight", NULL};
static const char *const LINK_REQUIRED[] = {"src", "dst", "label", NULL};
static const char *const UPDATE_ALLOWED[] = {"id", "label", "color", "weight", NULL};
static const char *const UPDATE_REQUIRED[] = {"id", NULL};
static const char *const COLORS[] = {"blue", "green", "red", "amber", "violet", "gray"};

StatusCode ops_add(Engine *engine, const LexedLine *line) {
  StatusCode status = lex_require_args(line, ADD_ALLOWED, ADD_REQUIRED);
  if (status != ST_OK) {
    return status;
  }
  const char *id = lex_read_id(line, "id", true, &status);
  if (status != ST_OK) {
    return status;
  }
  const char *label = lex_read_label(line, "label", true, &status);
  if (status != ST_OK) {
    return status;
  }
  const char *color = lex_read_enum(line, "color", COLORS, 6, "blue", &status);
  if (status != ST_OK) {
    return status;
  }
  int weight = lex_read_int(line, "weight", true, 50, 0, 100, &status);
  if (status != ST_OK) {
    return status;
  }
  Node node;
  status = dom_make_node(id, label, color, weight, &node);
  if (status != ST_OK) {
    return status;
  }
  if (reg_find_node(&engine->registry, id) >= 0) {
    return ST_EXISTS;
  }
  Snapshot *snapshot = jrn_capture_add_node(&node);
  if (snapshot == NULL) {
    return ST_BAD_ARG;
  }
  status = reg_add_node(&engine->registry, &node);
  if (status != ST_OK) {
    free(snapshot);
    return status;
  }
  jrn_remember(&engine->journal, snapshot);
  printf("OK ADD id=%s\n", id);
  return ST_OK;
}

StatusCode ops_link(Engine *engine, const LexedLine *line) {
  StatusCode status = lex_require_args(line, LINK_ALLOWED, LINK_REQUIRED);
  if (status != ST_OK) {
    return status;
  }
  const char *src = lex_read_id(line, "src", true, &status);
  if (status != ST_OK) {
    return status;
  }
  const char *dst = lex_read_id(line, "dst", true, &status);
  if (status != ST_OK) {
    return status;
  }
  const char *label = lex_read_label(line, "label", true, &status);
  if (status != ST_OK) {
    return status;
  }
  int weight = lex_read_int(line, "weight", true, 10, 0, 100, &status);
  if (status != ST_OK) {
    return status;
  }
  Edge edge;
  status = dom_make_edge(src, dst, label, weight, &edge);
  if (status != ST_OK) {
    return status;
  }
  Snapshot *snapshot = jrn_capture_add_edge(&edge);
  if (snapshot == NULL) {
    return ST_BAD_ARG;
  }
  status = reg_add_edge(&engine->registry, &edge);
  if (status != ST_OK) {
    free(snapshot);
    return status;
  }
  jrn_remember(&engine->journal, snapshot);
  printf("OK LINK src=%s dst=%s weight=%d\n", src, dst, weight);
  return ST_OK;
}

StatusCode ops_update(Engine *engine, const LexedLine *line) {
  StatusCode status = lex_require_args(line, UPDATE_ALLOWED, UPDATE_REQUIRED);
  if (status != ST_OK) {
    return status;
  }
  bool has_label = lex_has_arg(line, "label");
  bool has_color = lex_has_arg(line, "color");
  bool has_weight = lex_has_arg(line, "weight");
  if (!has_label && !has_color && !has_weight) {
    return ST_BAD_ARG;
  }
  const char *id = lex_read_id(line, "id", true, &status);
  if (status != ST_OK) {
    return status;
  }
  int found = reg_find_node(&engine->registry, id);
  if (found < 0) {
    return ST_NOT_FOUND;
  }
  const char *label = NULL;
  const char *color = NULL;
  int weight = 0;
  if (has_label) {
    label = lex_read_label(line, "label", true, &status);
    if (status != ST_OK) {
      return status;
    }
  }
  if (has_color) {
    color = lex_read_enum(line, "color", COLORS, 6, NULL, &status);
    if (status != ST_OK) {
      return status;
    }
  }
  if (has_weight) {
    weight = lex_read_int(line, "weight", false, 0, 0, 100, &status);
    if (status != ST_OK) {
      return status;
    }
  }
  Node old_node = engine->registry.nodes[found];
  Snapshot *snapshot = jrn_capture_update(&old_node);
  if (snapshot == NULL) {
    return ST_BAD_ARG;
  }
  status = dom_apply_update(&engine->registry.nodes[found], label, has_label,
                            color, has_color, weight, has_weight);
  if (status != ST_OK) {
    free(snapshot);
    return status;
  }
  jrn_remember(&engine->journal, snapshot);
  printf("OK UPDATE id=%s\n", id);
  return ST_OK;
}

StatusCode ops_remove(Engine *engine, const LexedLine *line) {
  static const char *const ALLOWED[] = {"id", NULL};
  static const char *const REQUIRED[] = {"id", NULL};
  StatusCode status = lex_require_args(line, ALLOWED, REQUIRED);
  if (status != ST_OK) {
    return status;
  }
  const char *id = lex_read_id(line, "id", true, &status);
  if (status != ST_OK) {
    return status;
  }
  if (reg_find_node(&engine->registry, id) < 0) {
    return ST_NOT_FOUND;
  }
  Snapshot *snapshot = jrn_capture_remove(&engine->registry, id);
  if (snapshot == NULL) {
    return ST_BAD_ARG;
  }
  status = reg_remove_node(&engine->registry, id);
  if (status != ST_OK) {
    free(snapshot);
    return status;
  }
  int removed = snapshot->incident_count;
  jrn_remember(&engine->journal, snapshot);
  printf("OK REMOVE id=%s edges=%d\n", id, removed);
  return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const LexedLine *line) {
  static const char *const ALLOWED[] = {"steps", NULL};
  static const char *const REQUIRED[] = {"steps", NULL};
  StatusCode status = lex_require_args(line, ALLOWED, REQUIRED);
  if (status != ST_OK) {
    return status;
  }
  int steps = lex_read_int(line, "steps", false, 0, 1, 1000, &status);
  if (status != ST_OK) {
    return status;
  }
  if (jrn_available(&engine->journal) == 0) {
    return ST_EMPTY;
  }
  status = jrn_rollback(&engine->registry, &engine->journal, steps);
  if (status != ST_OK) {
    return status;
  }
  printf("OK ROLLBACK steps=%d\n", steps);
  return ST_OK;
}
