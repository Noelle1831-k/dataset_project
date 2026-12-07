#include "common.h"

static const char *STATUS_VALUES[] = {"OPEN", "VOID", "SETTLED"};
static const char *SORT_VALUES[] = {"id", "prob", "edge"};
static const char *MODE_VALUES[] = {"filter", "board", "report"};

static void out_add(Output *out, const char *format, ...) {
  if (out->count >= MAX_OUTPUT) return;
  va_list args;
  va_start(args, format);
  vsnprintf(out->lines[out->count], MAX_ROW, format, args);
  va_end(args);
  out->count += 1;
}

static StatusCode require_id(const TokenMap *tokens, char *out) {
  const char *value = lex_get(tokens, "id");
  if (value == NULL) return ST_BAD_ARG;
  return lex_parse_text(value, out);
}

StatusCode ops_register(Engine *engine, const TokenMap *tokens, Output *out) {
  Match match;
  StatusCode status = dom_build_match(tokens, &match);
  if (status != ST_OK) return status;
  if (reg_contains(&engine->registry, match.id)) return ST_DUPLICATE;
  Snapshot snapshot;
  reg_snapshot(&engine->registry, &snapshot);
  jrn_capture(&engine->journal, &snapshot);
  status = reg_add(&engine->registry, &match);
  if (status != ST_OK) return status;
  out_add(out, "OK REGISTER id=%s total=%d", match.id, reg_count(&engine->registry));
  return ST_OK;
}

StatusCode ops_update(Engine *engine, const TokenMap *tokens, Output *out) {
  char id[MAX_TEXT + 1];
  StatusCode status = require_id(tokens, id);
  if (status != ST_OK) return status;
  TokenMap fields;
  fields.count = 0;
  for (int i = 0; i < tokens->count; ++i) {
    if (strcmp(tokens->items[i].key, "id") != 0) fields.items[fields.count++] = tokens->items[i];
  }
  if (fields.count == 0) return ST_BAD_ARG;
  const Match *current = reg_get(&engine->registry, id);
  if (current == NULL) return ST_NOT_FOUND;
  if (strcmp(current->status, "SETTLED") == 0) return ST_CONFLICT;
  const char *incoming = lex_get(&fields, "status");
  if (incoming == NULL) incoming = current->status;
  if (lex_choice_index(incoming, STATUS_VALUES, 3) < 0) return ST_BAD_ARG;
  if (strcmp(incoming, "SETTLED") == 0 && strcmp(current->status, "OPEN") != 0) {
    return ST_CONFLICT;
  }
  Match revised;
  status = dom_apply_fields(current, &fields, &revised);
  if (status != ST_OK) return status;
  Snapshot snapshot;
  reg_snapshot(&engine->registry, &snapshot);
  jrn_capture(&engine->journal, &snapshot);
  Match updated;
  status = reg_replace(&engine->registry, &revised, &updated);
  if (status != ST_OK) return status;
  out_add(out, "OK UPDATE id=%s status=%s rev=%" PRId64, updated.id, updated.status,
          updated.revision);
  return ST_OK;
}

StatusCode ops_remove(Engine *engine, const TokenMap *tokens, Output *out) {
  char id[MAX_TEXT + 1];
  StatusCode status = require_id(tokens, id);
  if (status != ST_OK) return status;
  if (reg_get(&engine->registry, id) == NULL) return ST_NOT_FOUND;
  Snapshot snapshot;
  reg_snapshot(&engine->registry, &snapshot);
  jrn_capture(&engine->journal, &snapshot);
  Match removed;
  status = reg_remove(&engine->registry, id, &removed);
  if (status != ST_OK) return status;
  out_add(out, "OK REMOVE id=%s total=%d", id, reg_count(&engine->registry));
  return ST_OK;
}

StatusCode ops_evaluate(Engine *engine, const TokenMap *tokens, Output *out) {
  const char *allowed[] = {"id", "stake"};
  StatusCode status = lex_only(tokens, allowed, 2);
  if (status != ST_OK) return status;
  char id[MAX_TEXT + 1];
  status = require_id(tokens, id);
  if (status != ST_OK) return status;
  const Match *match = reg_get(&engine->registry, id);
  if (match == NULL) return ST_NOT_FOUND;
  const char *stake_text = lex_get(tokens, "stake");
  if (stake_text == NULL) stake_text = "100";
  int64_t stake = 0;
  status = lex_parse_int(stake_text, 0, 100000, &stake);
  if (status != ST_OK) return status;
  int64_t probs[3];
  int64_t values[3];
  dom_probabilities(match, probs);
  dom_edges(match, values);
  const char *pick = dom_recommended(match);
  int64_t selected = values[0];
  if (strcmp(pick, "DRAW") == 0) selected = values[1];
  else if (strcmp(pick, "AWAY") == 0) selected = values[2];
  out_add(out, "OK EVAL id=%s home=%" PRId64 " draw=%" PRId64 " away=%" PRId64
          " pick=%s edge=%" PRId64 " stake=%" PRId64,
          match->id, probs[0], probs[1], probs[2], pick, selected, stake);
  return ST_OK;
}

static StatusCode parse_opt_text(const TokenMap *tokens, const char *key, OptText *out) {
  out->has = false;
  const char *value = lex_get(tokens, key);
  if (value == NULL) return ST_OK;
  StatusCode status = lex_parse_text(value, out->value);
  if (status == ST_OK) out->has = true;
  return status;
}

StatusCode ops_query(Engine *engine, const TokenMap *tokens, Output *out) {
  const char *mode_text = lex_get(tokens, "mode");
  if (mode_text == NULL) mode_text = "filter";
  int mode = lex_choice_index(mode_text, MODE_VALUES, 3);
  if (mode < 0) return ST_BAD_ARG;
  if (mode == 2) {
    const char *allowed[] = {"mode"};
    StatusCode status = lex_only(tokens, allowed, 1);
    if (status != ST_OK) return status;
    if (reg_count(&engine->registry) == 0) return ST_EMPTY;
    Summary summary;
    met_summarize(&engine->registry, &summary);
    char rendered[MAX_ROW];
    met_render_report(&summary, rendered, sizeof(rendered));
    out_add(out, "%s", rendered);
    return ST_OK;
  }
  if (mode == 1) {
    const char *allowed[] = {"mode", "league", "k"};
    StatusCode status = lex_only(tokens, allowed, 3);
    if (status != ST_OK) return status;
    OptText league;
    status = parse_opt_text(tokens, "league", &league);
    if (status != ST_OK) return status;
    const char *k_text = lex_get(tokens, "k");
    if (k_text == NULL) k_text = "5";
    int64_t k = 0;
    status = lex_parse_int(k_text, 1, 10, &k);
    if (status != ST_OK) return status;
    Match rows[MAX_MATCHES];
    int count = srch_leaderboard(&engine->registry, &league, (int)k, rows);
    for (int i = 0; i < count; ++i) {
      out_add(out, "ROW rank=%d id=%s edge=%" PRId64 " prob=%" PRId64,
              i + 1, rows[i].id, srch_top_edge(&rows[i]), srch_top_probability(&rows[i]));
    }
    out_add(out, "OK QUERY count=%d", count);
    return ST_OK;
  }
  const char *allowed[] = {"mode", "league", "status", "sort", "limit"};
  StatusCode status = lex_only(tokens, allowed, 5);
  if (status != ST_OK) return status;
  OptText league;
  OptText status_value;
  status = parse_opt_text(tokens, "league", &league);
  if (status != ST_OK) return status;
  status_value.has = false;
  const char *status_text = lex_get(tokens, "status");
  if (status_text != NULL) {
    int status_choice = lex_choice_index(status_text, STATUS_VALUES, 3);
    if (status_choice < 0) return ST_BAD_ARG;
    status_value.has = true;
    strcpy(status_value.value, STATUS_VALUES[status_choice]);
  }
  const char *sort_mode = lex_get(tokens, "sort");
  if (sort_mode == NULL) sort_mode = "id";
  if (lex_choice_index(sort_mode, SORT_VALUES, 3) < 0) return ST_BAD_ARG;
  const char *limit_text = lex_get(tokens, "limit");
  if (limit_text == NULL) limit_text = "64";
  int64_t limit = 0;
  status = lex_parse_int(limit_text, 1, 64, &limit);
  if (status != ST_OK) return status;
  Match rows[MAX_MATCHES];
  int count = srch_filter(&engine->registry, &league, &status_value, sort_mode, (int)limit, rows);
  for (int i = 0; i < count; ++i) {
    char rendered[MAX_ROW];
    met_render_filter_row(&rows[i], srch_top_probability(&rows[i]), srch_top_edge(&rows[i]),
                          rendered, sizeof(rendered));
    out_add(out, "%s", rendered);
  }
  out_add(out, "OK QUERY count=%d", count);
  return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const TokenMap *tokens, Output *out) {
  const char *allowed[] = {"steps"};
  StatusCode status = lex_only(tokens, allowed, 1);
  if (status != ST_OK) return status;
  const char *steps_text = lex_get(tokens, "steps");
  if (steps_text == NULL) steps_text = "1";
  int64_t steps = 0;
  status = lex_parse_int(steps_text, 1, 32, &steps);
  if (status != ST_OK) return status;
  RewindResult result;
  status = jrn_rewind(&engine->journal, (int)steps, &result);
  if (status != ST_OK) return status;
  reg_restore(&engine->registry, &result.state);
  out_add(out, "OK ROLLBACK steps=%d total=%d", result.actual, reg_count(&engine->registry));
  return ST_OK;
}
