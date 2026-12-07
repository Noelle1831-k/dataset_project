#include "common.h"

static StatusCode ops_int(const ParsedLine *line, const char *key, int64_t low,
                          int64_t high, int64_t *out) {
  return lex_parse_int(lex_get(line, key), low, high, out);
}

static StatusCode ops_field_bounds(const char *field, int64_t *low, int64_t *high) {
  *low = 0;
  if (strcmp(field, "goals") == 0) *high = GOALS_MAX;
  else if (strcmp(field, "assists") == 0) *high = ASSISTS_MAX;
  else if (strcmp(field, "shots") == 0) *high = SHOTS_MAX;
  else if (strcmp(field, "possession") == 0) *high = POSSESSION_MAX;
  else return ST_BAD_ARG;
  return ST_OK;
}

void eng_init(Engine *engine) {
  reg_init(&engine->registry);
  jrn_init(&engine->journal);
}

void eng_free(Engine *engine) {
  reg_free(&engine->registry);
  jrn_free(&engine->journal);
}

StatusCode ops_register(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
  static const char *required[] = {"id", "name"};
  StatusCode code = lex_validate(line, required, 2, NULL, 0);
  if (code != ST_OK) return code;
  const char *id = lex_get(line, "id");
  const char *name = lex_get(line, "name");
  if (!lex_valid_id(id) || !lex_valid_name(name)) return ST_BAD_ARG;
  if (reg_find(&engine->registry, id) != NULL) return ST_DUP;
  if (!jrn_capture(&engine->journal, &engine->registry)) return ST_INTERNAL;
  Team team;
  dom_team_init(&team, id, name);
  if (!reg_add(&engine->registry, &team)) return ST_INTERNAL;
  snprintf(out, cap, "OK REGISTER id=%s", id);
  return ST_OK;
}

StatusCode ops_record(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
  static const char *required[] = {"team", "goals", "assists", "shots", "possession"};
  StatusCode code = lex_validate(line, required, 5, NULL, 0);
  if (code != ST_OK) return code;
  const char *raw_id = lex_get(line, "team");
  if (!lex_valid_id(raw_id)) return ST_BAD_ARG;
  Team *team = reg_find(&engine->registry, raw_id);
  if (team == NULL) return ST_NOT_FOUND;
  int64_t goals = 0;
  int64_t assists = 0;
  int64_t shots = 0;
  int64_t possession = 0;
  code = ops_int(line, "goals", 0, GOALS_MAX, &goals);
  if (code == ST_OK) code = ops_int(line, "assists", 0, ASSISTS_MAX, &assists);
  if (code == ST_OK) code = ops_int(line, "shots", 0, SHOTS_MAX, &shots);
  if (code == ST_OK) code = ops_int(line, "possession", 0, POSSESSION_MAX, &possession);
  if (code != ST_OK) return code;
  if (goals > shots) return ST_CONFLICT;
  if (!jrn_capture(&engine->journal, &engine->registry)) return ST_INTERNAL;
  int64_t gid = team->next_gid;
  if (!dom_team_add_game(team, gid, goals, assists, shots, possession)) {
    return ST_INTERNAL;
  }
  team->next_gid += 1;
  reg_recount(&engine->registry);
  snprintf(out, cap, "OK RECORD team=%s game=%" PRId64, team->id, gid);
  return ST_OK;
}

StatusCode ops_update(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
  static const char *required[] = {"team", "game", "field", "value"};
  StatusCode code = lex_validate(line, required, 4, NULL, 0);
  if (code != ST_OK) return code;
  const char *raw_id = lex_get(line, "team");
  if (!lex_valid_id(raw_id)) return ST_BAD_ARG;
  Team *team = reg_find(&engine->registry, raw_id);
  if (team == NULL) return ST_NOT_FOUND;
  int64_t gid = 0;
  code = ops_int(line, "game", 1, 1000000, &gid);
  if (code != ST_OK) return code;
  Game *game = dom_find_game(team, gid);
  if (game == NULL) return ST_NOT_FOUND;
  const char *field = lex_get(line, "field");
  int64_t low = 0;
  int64_t high = 0;
  code = ops_field_bounds(field, &low, &high);
  if (code != ST_OK) return code;
  int64_t value = 0;
  code = ops_int(line, "value", low, high, &value);
  if (code != ST_OK) return code;
  Game candidate = *game;
  if (strcmp(field, "goals") == 0) candidate.goals = value;
  else if (strcmp(field, "assists") == 0) candidate.assists = value;
  else if (strcmp(field, "shots") == 0) candidate.shots = value;
  else candidate.possession = value;
  if (candidate.goals > candidate.shots) return ST_CONFLICT;
  if (!jrn_capture(&engine->journal, &engine->registry)) return ST_INTERNAL;
  if (strcmp(field, "goals") == 0) game->goals = value;
  else if (strcmp(field, "assists") == 0) game->assists = value;
  else if (strcmp(field, "shots") == 0) game->shots = value;
  else game->possession = value;
  snprintf(out, cap, "OK UPDATE team=%s game=%" PRId64 " field=%s",
           team->id, game->gid, field);
  return ST_OK;
}

StatusCode ops_remove(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
  static const char *required[] = {"team", "game"};
  StatusCode code = lex_validate(line, required, 2, NULL, 0);
  if (code != ST_OK) return code;
  const char *raw_id = lex_get(line, "team");
  if (!lex_valid_id(raw_id)) return ST_BAD_ARG;
  Team *team = reg_find(&engine->registry, raw_id);
  if (team == NULL) return ST_NOT_FOUND;
  int64_t gid = 0;
  code = ops_int(line, "game", 1, 1000000, &gid);
  if (code != ST_OK) return code;
  Game *game = dom_find_game(team, gid);
  if (game == NULL) return ST_NOT_FOUND;
  if (!jrn_capture(&engine->journal, &engine->registry)) return ST_INTERNAL;
  if (!dom_remove_game(team, game)) return ST_NOT_FOUND;
  reg_recount(&engine->registry);
  snprintf(out, cap, "OK REMOVE team=%s game=%" PRId64, team->id, gid);
  return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
  static const char *required[] = {"steps"};
  StatusCode code = lex_validate(line, required, 1, NULL, 0);
  if (code != ST_OK) return code;
  int64_t steps = 0;
  code = ops_int(line, "steps", 1, 1000000, &steps);
  if (code != ST_OK) return code;
  if (!jrn_can_rollback(&engine->journal, steps)) return ST_EMPTY;
  Registry saved;
  reg_init(&saved);
  if (!jrn_unwind(&engine->journal, steps, &saved)) return ST_EMPTY;
  reg_free(&engine->registry);
  engine->registry = saved;
  reg_recount(&engine->registry);
  snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " teams=%zu",
           steps, reg_count(&engine->registry));
  return ST_OK;
}
