#include "common.h"

typedef void (*Handler)(OpsEngine *, const Lexed *);

static Handler const ROUTER[CMD_EXIT + 1] = {
    [CMD_REGISTER] = ops_register,
    [CMD_UPDATE] = ops_update,
    [CMD_REMOVE] = ops_remove,
    [CMD_ROLLBACK] = ops_rollback,
    [CMD_FILTER] = ops_filter,
    [CMD_LEADERBOARD] = ops_leaderboard,
    [CMD_REPORT] = ops_report,
};

int main(void) {
  static char line[1024];
  static char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
  OpsEngine engine;
  ops_init(&engine);
  while (fgets(line, sizeof line, stdin) != NULL) {
    Lexed in;
    int count = lex_split(line, tokens, LEX_MAX_TOKENS);
    if (count == 0) {
      continue;
    }
    lex_decode(tokens, count, &in);
    if (in.error != NULL) {
      printf("ERR %s\n", in.error);
      continue;
    }
    if (in.cmd == CMD_EXIT) {
      break;
    }
    if (ROUTER[in.cmd] != NULL) {
      ROUTER[in.cmd](&engine, &in);
    }
  }
  ops_dispose(&engine);
  return 0;
}
