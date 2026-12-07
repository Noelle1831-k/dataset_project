#include "common.h"

static StatusCode cli_dispatch(Engine *engine, const LexedLine *line, bool *stop) {
  *stop = false;
  if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
    if (line->arg_count != 0) {
      return ST_SYNTAX;
    }
    *stop = true;
    return ST_OK;
  }
  if (strcmp(line->command, "ADD") == 0) {
    return ops_add(engine, line);
  }
  if (strcmp(line->command, "LINK") == 0) {
    return ops_link(engine, line);
  }
  if (strcmp(line->command, "UPDATE") == 0) {
    return ops_update(engine, line);
  }
  if (strcmp(line->command, "REMOVE") == 0) {
    return ops_remove(engine, line);
  }
  if (strcmp(line->command, "ROLLBACK") == 0) {
    return ops_rollback(engine, line);
  }
  if (strcmp(line->command, "FILTER") == 0) {
    return srch_filter(&engine->registry, line);
  }
  if (strcmp(line->command, "REPORT") == 0) {
    return met_report(&engine->registry, line);
  }
  return ST_UNKNOWN_CMD;
}

int main(void) {
  Engine engine;
  ops_init(&engine);
  char buffer[NG_LINE_MAX];
  while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
    LexedLine line;
    bool present = false;
    bool stop = false;
    StatusCode status = lex_parse_line(buffer, &line, &present);
    if (status != ST_OK) {
      printf("ERR %s\n", ng_status_text(status));
      continue;
    }
    if (!present) {
      continue;
    }
    status = cli_dispatch(&engine, &line, &stop);
    if (status != ST_OK) {
      printf("ERR %s\n", ng_status_text(status));
      continue;
    }
    if (stop) {
      break;
    }
  }
  jrn_free(&engine.journal);
  return 0;
}
