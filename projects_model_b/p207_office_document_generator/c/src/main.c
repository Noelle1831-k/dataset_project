#include "common.h"

static const char *met_err_text(StatusCode status) {
  switch (status) {
    case ST_SYNTAX:
      return "SYNTAX";
    case ST_BAD_ARG:
      return "BAD_ARG";
    case ST_EXISTS:
      return "EXISTS";
    case ST_NOT_FOUND:
      return "NOT_FOUND";
    case ST_EMPTY:
      return "EMPTY";
    default:
      return "UNKNOWN";
  }
}

static void met_upper(char *text) {
  char *cursor = text;
  for (cursor = text; *cursor != '\0'; cursor++) {
    *cursor = (char)toupper((unsigned char)*cursor);
  }
}

int main(void) {
  Registry reg;
  Journal journal;
  char line[LEX_MAX_LINE];
  reg_init(&reg);
  jrn_init(&journal);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    TokenList tokens;
    TokenList args;
    StatusCode status = ST_OK;
    int index = 0;
    if (lex_split(line, &tokens) != ST_OK) {
      printf("ERR SYNTAX\n");
      continue;
    }
    if (tokens.count == 0) {
      continue;
    }
    met_upper(tokens.items[0]);
    args.count = tokens.count - 1;
    for (index = 0; index < args.count; index++) {
      args.items[index] = tokens.items[index + 1];
    }
    if (strcmp(tokens.items[0], "CREATE") == 0 ||
        strcmp(tokens.items[0], "UPDATE") == 0 ||
        strcmp(tokens.items[0], "REMOVE") == 0 ||
        strcmp(tokens.items[0], "ROLLBACK") == 0) {
      status = ops_dispatch(tokens.items[0], &reg, &journal, &args);
    } else if (strcmp(tokens.items[0], "FILTER") == 0) {
      status = srch_filter(&reg, &args);
    } else if (strcmp(tokens.items[0], "RANK") == 0) {
      status = srch_rank(&reg, &args);
    } else if (strcmp(tokens.items[0], "REPORT") == 0) {
      status = args.count == 0 ? met_report(&reg) : ST_SYNTAX;
    } else if (strcmp(tokens.items[0], "INSPECT") == 0) {
      status = met_inspect(&reg, &args);
    } else if (strcmp(tokens.items[0], "EXIT") == 0 ||
               strcmp(tokens.items[0], "QUIT") == 0) {
      break;
    } else {
      printf("ERR UNKNOWN\n");
      continue;
    }
    if (status != ST_OK) {
      printf("ERR %s\n", met_err_text(status));
    }
  }
  jrn_free(&journal);
  return 0;
}
