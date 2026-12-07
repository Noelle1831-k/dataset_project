#include "common.h"

StatusCode cmd_dispatch(Engine *engine, const char *command, const ArgMap *args, Text *out) {
  if (strcmp(command, "DEFINE") == 0) return ops_define(engine, args, out);
  if (strcmp(command, "UPDATE") == 0) return ops_update(engine, args, out);
  if (strcmp(command, "REMOVE") == 0) return ops_remove(engine, args, out);
  if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(engine, args, out);
  if (strcmp(command, "FILTER") == 0) return srch_filter(&engine->registry, args, out);
  if (strcmp(command, "REPORT") == 0) return met_report(&engine->registry, out);
  return lex_fail(ST_BAD_ARG, "UNKNOWN_CMD");
}

int main(void) {
  Engine engine;
  Text out;
  char line[1024];
  if (engine_init(&engine) != ST_OK) return 0;
  txt_init(&out);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    char command[20];
    ArgMap args;
    StatusCode status;
    if (strspn(line, " \t\r\n") == strlen(line)) continue;
    lex_clear_error();
    txt_reset(&out);
    status = lex_parse_line(line, command, sizeof(command), &args);
    if (status == ST_OK) {
      if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
      status = cmd_dispatch(&engine, command, &args, &out);
    }
    if (status == ST_OK) {
      printf("%s\n", out.data);
    } else {
      printf("ERR %s\n", lex_error_code());
    }
  }
  engine_free(&engine);
  return 0;
}
