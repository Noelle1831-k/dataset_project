#include "app.h"

void dispatch(Store *st, char tokens[][TOK_LEN], int n, Output *out) {
  const char *cmd = tokens[0];
  if (strcmp(cmd, "ADDEX") == 0) {
    cmdAddEx(st, tokens, n, out);
  } else if (strcmp(cmd, "UPDEX") == 0) {
    cmdUpdEx(st, tokens, n, out);
  } else if (strcmp(cmd, "DELEX") == 0) {
    cmdDelEx(st, tokens, n, out);
  } else if (strcmp(cmd, "SETGOAL") == 0) {
    cmdSetGoal(st, tokens, n, out);
  } else if (strcmp(cmd, "LOG") == 0) {
    cmdLog(st, tokens, n, out);
  } else if (strcmp(cmd, "PLAN") == 0) {
    cmdPlan(st, tokens, n, out);
  } else if (strcmp(cmd, "RANK") == 0) {
    cmdRank(st, tokens, n, out);
  } else if (strcmp(cmd, "LIST") == 0) {
    cmdList(st, tokens, n, out);
  } else if (strcmp(cmd, "STATS") == 0) {
    cmdStats(st, tokens, n, out);
  } else if (strcmp(cmd, "UNDO") == 0) {
    cmdUndo(st, tokens, n, out);
  } else {
    outputAdd(out, "ERR CMD");
  }
}

int main(void) {
  static Store store;
  static Output out;
  char line[1024];
  char tokens[MAX_TOK][TOK_LEN];
  int i = 0;
  storeInit(&store);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int n = splitLine(line, tokens, MAX_TOK);
    if (n == 0) {
      continue;
    }
    if (strcmp(tokens[0], "QUIT") == 0) {
      break;
    }
    outputReset(&out);
    dispatch(&store, tokens, n, &out);
    for (i = 0; i < out.count; i += 1) {
      fputs(out.lines[i], stdout);
      fputc('\n', stdout);
    }
  }
  return 0;
}
