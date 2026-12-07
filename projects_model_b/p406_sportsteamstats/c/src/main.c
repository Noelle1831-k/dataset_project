#include "common.h"

static bool main_metric_valid(const char *metric) {
  return strcmp(metric, "score") == 0 || strcmp(metric, "goals") == 0 ||
         strcmp(metric, "assists") == 0 || strcmp(metric, "shots") == 0 ||
         strcmp(metric, "possession") == 0 || strcmp(metric, "accuracy") == 0;
}

static StatusCode main_command(Engine *engine, const ParsedLine *line, char *out,
                               size_t cap, bool *stop) {
  *stop = false;
  out[0] = '\0';
  if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
    if (line->count != 0) return ST_BAD_ARG;
    *stop = true;
    return ST_OK;
  }
  if (strcmp(line->command, "REGISTER") == 0) return ops_register(engine, line, out, cap);
  if (strcmp(line->command, "RECORD") == 0) return ops_record(engine, line, out, cap);
  if (strcmp(line->command, "UPDATE") == 0) return ops_update(engine, line, out, cap);
  if (strcmp(line->command, "REMOVE") == 0) return ops_remove(engine, line, out, cap);
  if (strcmp(line->command, "ROLLBACK") == 0) return ops_rollback(engine, line, out, cap);
  if (strcmp(line->command, "REPORT") == 0) {
    static const char *optional[] = {"team"};
    StatusCode code = lex_validate(line, NULL, 0, optional, 1);
    if (code != ST_OK) return code;
    const char *raw_id = lex_get(line, "team");
    if (raw_id != NULL) {
      if (!lex_valid_id(raw_id)) return ST_BAD_ARG;
      const Team *team = reg_find_const(&engine->registry, raw_id);
      if (team == NULL) return ST_NOT_FOUND;
      TeamStats stats;
      met_aggregate(team, &stats);
      met_print_team(&stats);
    } else {
      met_print_all(&engine->registry);
    }
    return ST_OK;
  }
  if (strcmp(line->command, "RANK") == 0) {
    static const char *required[] = {"metric"};
    static const char *optional[] = {"top", "min_games", "min_possession"};
    StatusCode code = lex_validate(line, required, 1, optional, 3);
    if (code != ST_OK) return code;
    char metric[VALUE_SIZE];
    snprintf(metric, sizeof(metric), "%s", lex_get(line, "metric"));
    for (size_t index = 0; metric[index] != '\0'; index += 1) {
      metric[index] = (char)tolower((unsigned char)metric[index]);
    }
    if (!main_metric_valid(metric)) return ST_BAD_ARG;
    const char *top_text = lex_get(line, "top");
    const char *games_text = lex_get(line, "min_games");
    const char *possession_text = lex_get(line, "min_possession");
    int64_t top = 10;
    int64_t min_games = 0;
    int64_t min_possession = 0;
    code = lex_parse_int(top_text == NULL ? "10" : top_text, 1, 100, &top);
    if (code == ST_OK) {
      code = lex_parse_int(games_text == NULL ? "0" : games_text, 0, 999, &min_games);
    }
    if (code == ST_OK) {
      code = lex_parse_int(possession_text == NULL ? "0" : possession_text, 0, 100,
                           &min_possession);
    }
    if (code != ST_OK) return code;
    size_t capacity = reg_count(&engine->registry);
    TeamStats *rows = NULL;
    if (capacity > 0) {
      rows = (TeamStats *)malloc(capacity * sizeof(TeamStats));
      if (rows == NULL) return ST_INTERNAL;
    }
    size_t count = srch_rank(&engine->registry, metric, top, min_games, min_possession,
                             rows, capacity);
    met_print_rank(metric, rows, count);
    free(rows);
    return ST_OK;
  }
  return ST_UNKNOWN;
}

int main(void) {
  Engine engine;
  eng_init(&engine);
  char raw[4096];
  while (fgets(raw, sizeof(raw), stdin) != NULL) {
    ParsedLine line;
    StatusCode code = lex_split(raw, &line);
    if (code != ST_OK) {
      printf("ERR %s\n", lex_status_name(code));
      continue;
    }
    if (line.empty) continue;
    char out[VALUE_SIZE];
    bool stop = false;
    code = main_command(&engine, &line, out, sizeof(out), &stop);
    if (code == ST_OK) {
      if (out[0] != '\0') printf("%s\n", out);
    } else {
      printf("ERR %s\n", lex_status_name(code));
    }
    if (stop) break;
  }
  eng_free(&engine);
  return 0;
}
