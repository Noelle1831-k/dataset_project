#include "app.h"

void dispatch(Store *state, History *hist, char *tokens[], int n) {
  char command[32];
  command_of(tokens[0], command, sizeof(command));
  if (strcmp(command, "ATHLETE") == 0) {
    cmd_athlete(state, hist, tokens, n);
  } else if (strcmp(command, "EXERCISE") == 0) {
    cmd_exercise(state, hist, tokens, n);
  } else if (strcmp(command, "INJURY") == 0) {
    cmd_injury(state, hist, tokens, n);
  } else if (strcmp(command, "PROGRESS") == 0) {
    cmd_progress(state, hist, tokens, n);
  } else if (strcmp(command, "ROUTINE") == 0) {
    cmd_routine(state, hist, tokens, n);
  } else if (strcmp(command, "STATUS") == 0) {
    cmd_status(state, tokens, n);
  } else if (strcmp(command, "LIST") == 0) {
    cmd_list(state, tokens, n);
  } else if (strcmp(command, "RANK") == 0) {
    cmd_rank(state, tokens, n);
  } else if (strcmp(command, "STATS") == 0) {
    if (n != 1) {
      printf("ERR ARG\n");
    } else {
      cmd_stats(state);
    }
  } else if (strcmp(command, "UNDO") == 0) {
    if (n != 1) {
      printf("ERR ARG\n");
    } else {
      undo(state, hist);
    }
  } else {
    printf("ERR CMD\n");
  }
}

int main(void) {
  Store *state = store_create();
  History hist;
  char line[1024];
  char command[32];
  char *tokens[TOKEN_CAP];
  if (state == NULL) {
    return 1;
  }
  history_init(&hist);
  while (fgets(line, (int)sizeof(line), stdin) != NULL) {
    int n = tokenize(line, tokens, TOKEN_CAP);
    if (n == 0) {
      continue;
    }
    command_of(tokens[0], command, sizeof(command));
    if (strcmp(command, "QUIT") == 0) {
      if (n != 1) {
        printf("ERR ARG\n");
        continue;
      }
      break;
    }
    dispatch(state, &hist, tokens, n);
  }
  store_destroy(state);
  return 0;
}
