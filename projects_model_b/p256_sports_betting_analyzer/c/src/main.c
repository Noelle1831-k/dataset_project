#include "common.h"

static StatusCode dispatch(Engine *engine, const char *command, const TokenMap *tokens,
                           Output *out) {
  if (strcmp(command, "REGISTER") == 0) return ops_register(engine, tokens, out);
  if (strcmp(command, "UPDATE") == 0) return ops_update(engine, tokens, out);
  if (strcmp(command, "REMOVE") == 0) return ops_remove(engine, tokens, out);
  if (strcmp(command, "EVAL") == 0) return ops_evaluate(engine, tokens, out);
  if (strcmp(command, "QUERY") == 0) return ops_query(engine, tokens, out);
  if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(engine, tokens, out);
  return ST_SYNTAX;
}

int main(void) {
  Engine engine;
  reg_init(&engine.registry);
  jrn_init(&engine.journal);
  char line[MAX_LINE + 1];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    ParsedLine parsed;
    bool present = false;
    StatusCode status = lex_tokenize(line, &parsed, &present);
    if (status != ST_OK) {
      printf("ERR %s\n", status_name(status));
      continue;
    }
    if (!present) continue;
    if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
      if (parsed.tokens.count > 0) {
        printf("ERR %s\n", status_name(ST_BAD_ARG));
        continue;
      }
      printf("OK EXIT\n");
      break;
    }
    Output out;
    out.count = 0;
    status = dispatch(&engine, parsed.command, &parsed.tokens, &out);
    if (status != ST_OK) {
      printf("ERR %s\n", status_name(status));
      continue;
    }
    for (int i = 0; i < out.count; ++i) printf("%s\n", out.lines[i]);
  }
  return 0;
}
