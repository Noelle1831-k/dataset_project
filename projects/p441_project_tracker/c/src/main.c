#include "app.h"

#define LINE_MAX_BYTES 4096
#define MAX_TOKS 64

void dispatch(char **toks, int ntok) {
  const char *cmd = toks[0];
  if (strcmp(cmd, "ADD") == 0) {
    cmd_add(toks, ntok);
  } else if (strcmp(cmd, "SET") == 0) {
    cmd_set(toks, ntok);
  } else if (strcmp(cmd, "ASSIGN") == 0) {
    cmd_assign(toks, ntok);
  } else if (strcmp(cmd, "LOG") == 0) {
    cmd_log(toks, ntok);
  } else if (strcmp(cmd, "DEL") == 0) {
    cmd_del(toks, ntok);
  } else if (strcmp(cmd, "UNDO") == 0) {
    cmd_undo(toks, ntok);
  } else if (strcmp(cmd, "LIST") == 0) {
    cmd_list(toks, ntok);
  } else if (strcmp(cmd, "RANK") == 0) {
    cmd_rank(toks, ntok);
  } else if (strcmp(cmd, "STATS") == 0) {
    cmd_stats(toks, ntok);
  } else {
    printf("ERR CMD\n");
  }
}

int main(void) {
  char line[LINE_MAX_BYTES];
  char *toks[MAX_TOKS];
  reset_store();
  reset_history();
  while (fgets(line, sizeof(line), stdin) != NULL) {
    int ntok = split_line(line, toks, MAX_TOKS);
    if (ntok == 0) {
      continue;
    }
    if (strcmp(toks[0], "QUIT") == 0) {
      break;
    }
    dispatch(toks, ntok);
  }
  return 0;
}
