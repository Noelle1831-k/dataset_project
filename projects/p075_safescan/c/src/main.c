#include "app.h"

void dispatch_line(char tokens[][MAX_TOKEN], int count, Store *store) {
  if (count <= 0) {
    return;
  }
  const char *command = tokens[0];
  if (token_eq_ci(command, "ADD")) {
    cmd_add(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "SCAN")) {
    cmd_scan(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "INTEGRITY")) {
    cmd_integrity(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "SET")) {
    cmd_set(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "DEL")) {
    cmd_del(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "UNDO")) {
    cmd_undo(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "SHOW")) {
    cmd_show(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "LIST")) {
    cmd_list(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "RANK")) {
    cmd_rank(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "STATS")) {
    cmd_stats(tokens + 1, count - 1, store);
  } else if (token_eq_ci(command, "HIST")) {
    if (count != 1) {
      printf("ERR SYNTAX\n");
    } else {
      printf("HIST %d\n", history_depth(store));
    }
  } else {
    printf("ERR SYNTAX\n");
  }
}

int run_loop(FILE *input) {
  static Store store;
  store_init(&store);
  char line[4096];
  while (fgets(line, sizeof(line), input) != NULL) {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count = split_tokens(line, tokens, MAX_TOKENS);
    if (count == 0) {
      continue;
    }
    if (token_eq_ci(tokens[0], "QUIT")) {
      return 0;
    }
    dispatch_line(tokens, count, &store);
  }
  return 0;
}

int main(void) {
  return run_loop(stdin);
}
