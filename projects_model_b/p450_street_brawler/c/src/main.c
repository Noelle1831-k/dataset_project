#include "common.h"

static Arena arena;

int main(void) {
  char raw[4096];
  ops_engine_init(&arena);
  while (fgets(raw, sizeof(raw), stdin) != NULL) {
    ParsedLine line;
    int blank = 0;
    StatusCode status = lex_parse_line(raw, &line, &blank);
    if (blank) continue;
    if (status != ST_OK) {
      printf("ERR %s\n", lex_status_name(status));
      continue;
    }
    if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
      if (line.nargs > 0) {
        printf("ERR BAD_ARG\n");
        continue;
      }
      break;
    }
    status = ops_execute(&arena, &line);
    if (status != ST_OK) {
      printf("ERR %s\n", lex_status_name(status));
    }
  }
  return 0;
}
