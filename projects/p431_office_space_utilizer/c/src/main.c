#include "app.h"

static int dispatch(Store *store, History *history, char tokens[][MAX_TOKEN], int count) {
  if (count == 0) {
    return 1;
  }
  const char *command = tokens[0];
  if (strcmp(command, "ADD") == 0) {
    mutation_add(store, history, tokens, count);
    return 1;
  }
  if (strcmp(command, "OCC") == 0) {
    mutation_occ(store, history, tokens, count);
    return 1;
  }
  if (strcmp(command, "DEL") == 0) {
    mutation_del(store, history, tokens, count);
    return 1;
  }
  if (strcmp(command, "UTIL") == 0) {
    query_util(store, tokens, count);
    return 1;
  }
  if (strcmp(command, "OVER") == 0) {
    query_over(store, tokens, count);
    return 1;
  }
  if (strcmp(command, "ZONE") == 0) {
    query_zone(store, tokens, count);
    return 1;
  }
  if (strcmp(command, "RANK") == 0) {
    rank_command(store, tokens, count);
    return 1;
  }
  if (strcmp(command, "STATS") == 0) {
    if (count != 1) {
      printf("%s\n", ERR_ARG);
    } else {
      stats_command(store);
    }
    return 1;
  }
  if (strcmp(command, "UNDO") == 0) {
    if (count != 1) {
      printf("%s\n", ERR_ARG);
    } else {
      undo_command(history, store);
    }
    return 1;
  }
  if (strcmp(command, "QUIT") == 0) {
    return 0;
  }
  printf("%s\n", ERR_CMD);
  return 1;
}

int main(void) {
  static Store store;
  static History history;
  char line[1024];
  store.count = 0;
  history.count = 0;
  while (fgets(line, (int)sizeof(line), stdin) != NULL) {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    int count = tokenize(line, tokens, MAX_TOKENS);
    if (count == 0) {
      continue;
    }
    if (!dispatch(&store, &history, tokens, count)) {
      break;
    }
  }
  return 0;
}
