#include "common.h"

static bool report_key(const char *key) {
  return strcmp(key, "type") == 0 || strcmp(key, "minlevel") == 0 ||
         strcmp(key, "sort") == 0 || strcmp(key, "top") == 0;
}

static void handle_report(Engine *engine, const ParsedLine *line) {
  Structure matched[MAX_STRUCTURES];
  int count = 0;
  int shown = 0;
  int kind = -1;
  int index = 0;
  int64_t minlevel = 1;
  int64_t limit = -1;
  const char *mode = "score";
  const char *error = NULL;
  char text[256];
  Summary summary;
  for (index = 0; index < line->npairs; ++index) {
    if (!report_key(line->pairs[index].key)) {
      printf("ERR BAD_ARG\n");
      return;
    }
  }
  if (!engine->realm.initialized) {
    printf("ERR NO_KINGDOM\n");
    return;
  }
  index = lex_find(line, "type");
  if (index >= 0 && dom_type_index(line->pairs[index].value) < 0) {
    printf("ERR BAD_TYPE\n");
    return;
  }
  if (index >= 0) {
    kind = dom_type_index(line->pairs[index].value);
  }
  if (!lex_opt_int_arg(line, "minlevel", &minlevel, &error) || minlevel < 1 ||
      minlevel > MAX_LEVEL) {
    printf("ERR BAD_VALUE\n");
    return;
  }
  index = lex_find(line, "sort");
  if (index >= 0) {
    mode = line->pairs[index].value;
  }
  if (!srch_valid_sort(mode)) {
    printf("ERR BAD_ARG\n");
    return;
  }
  if (!lex_opt_int_arg(line, "top", &limit, &error) ||
      (lex_find(line, "top") >= 0 && (limit < 1 || limit > MAX_STRUCTURES))) {
    printf("ERR BAD_VALUE\n");
    return;
  }
  count = srch_filter(engine->realm.structs, engine->realm.nstruct, kind, minlevel,
                      matched);
  srch_sort(matched, count, mode);
  shown = srch_top_k(count, limit);
  summary = met_summarize(matched, count);
  met_format_header(&summary, shown, text, sizeof(text));
  printf("%s\n", text);
  for (index = 0; index < shown; ++index) {
    met_format_row(&matched[index], text, sizeof(text));
    printf("%s\n", text);
  }
}

static void dispatch(Engine *engine, const ParsedLine *line) {
  if (strcmp(line->verb, "INIT") == 0) {
    ops_handle_init(engine, line);
  } else if (strcmp(line->verb, "BUILD") == 0) {
    ops_handle_build(engine, line);
  } else if (strcmp(line->verb, "UPGRADE") == 0) {
    ops_handle_upgrade(engine, line);
  } else if (strcmp(line->verb, "TICK") == 0) {
    ops_handle_tick(engine, line);
  } else if (strcmp(line->verb, "DIPLOMACY") == 0) {
    ops_handle_diplomacy(engine, line);
  } else if (strcmp(line->verb, "MARCH") == 0) {
    ops_handle_march(engine, line);
  } else if (strcmp(line->verb, "REPORT") == 0) {
    handle_report(engine, line);
  } else if (strcmp(line->verb, "ROLLBACK") == 0) {
    ops_handle_rollback(engine, line);
  } else {
    printf("ERR UNKNOWN_CMD\n");
  }
}

int main(void) {
  Engine engine;
  char raw[1024];
  ParsedLine line;
  ops_engine_init(&engine);
  while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
    if (lex_is_blank(raw)) {
      continue;
    }
    if (lex_parse(raw, &line) != ST_OK) {
      printf("ERR %s\n", line.error);
      continue;
    }
    if (strcmp(line.verb, "EXIT") == 0 || strcmp(line.verb, "QUIT") == 0) {
      if (line.npairs > 0) {
        printf("ERR BAD_ARG\n");
        continue;
      }
      return 0;
    }
    dispatch(&engine, &line);
  }
  return 0;
}
