#include "app.h"

static bool is_mutating(const char *cmd) {
  return strcmp(cmd, "DEPLOY") == 0 || strcmp(cmd, "UPGRADE") == 0 ||
         strcmp(cmd, "RETIRE") == 0 || strcmp(cmd, "STEP") == 0;
}

static void run_mutation(State *state, char **args, int argc,
                         const char *cmd, Lines *out) {
  if (strcmp(cmd, "DEPLOY") == 0) {
    cmd_deploy(state, args, argc, out);
  } else if (strcmp(cmd, "UPGRADE") == 0) {
    cmd_upgrade(state, args, argc, out);
  } else if (strcmp(cmd, "RETIRE") == 0) {
    cmd_retire(state, args, argc, out);
  } else {
    cmd_step(state, args, argc, out);
  }
}

static void dispatch(State *state, History *history, char **tokens,
                     int count, Lines *out) {
  const char *cmd = tokens[0];
  char **args = tokens + 1;
  int argc = count - 1;
  if (strcmp(cmd, "INIT") == 0) {
    history_clear(history);
    cmd_init(state, args, argc, out);
    return;
  }
  if (is_mutating(cmd)) {
    history_push(history, state);
    run_mutation(state, args, argc, cmd, out);
    if (out->count > 0 && strncmp(out->rows[0], "ERR ", 4) == 0) {
      history_rollback(history, state);
    }
    return;
  }
  if (strcmp(cmd, "QUERY") == 0) {
    query_lines(state, args, argc, out);
    return;
  }
  if (strcmp(cmd, "STATS") == 0) {
    if (argc != 0) {
      lines_put(out, "ERR SYNTAX");
      return;
    }
    stats_lines(state, out);
    return;
  }
  if (strcmp(cmd, "UNDO") == 0) {
    if (argc != 0) {
      lines_put(out, "ERR SYNTAX");
      return;
    }
    if (!state->inited) {
      lines_put(out, "ERR NO_INIT");
      return;
    }
    if (!history_rollback(history, state)) {
      lines_put(out, "ERR NO_HISTORY");
      return;
    }
    lines_put(out, "ROLLBACK DEPTH=%d TICK=%d",
              history_depth(history), state->tick);
    return;
  }
  if (strcmp(cmd, "TOP") == 0) {
    if (!state->inited) {
      lines_put(out, "ERR NO_INIT");
      return;
    }
    if (argc != 1) {
      lines_put(out, "ERR SYNTAX");
      return;
    }
    int k = 0;
    if (!parse_integer(args[0], &k) || k < 1 || k > state->unit_count) {
      lines_put(out, "ERR ARG");
      return;
    }
    top_lines(state, k, out);
    return;
  }
  lines_put(out, "ERR UNKNOWN_CMD");
}

int main(void) {
  State state;
  History history;
  state_init(&state);
  history_clear(&history);
  char line[LINE_CAP];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    char *tokens[MAX_TOKENS];
    int count = tokenize(line, tokens, MAX_TOKENS);
    if (count == 0) {
      continue;
    }
    if (strcmp(tokens[0], "QUIT") == 0) {
      if (count != 1) {
        printf("ERR SYNTAX\n");
        continue;
      }
      if (state.inited) {
        printf("BYE TICK=%d\n", state.tick);
      } else {
        printf("BYE\n");
      }
      return 0;
    }
    Lines out;
    lines_init(&out);
    dispatch(&state, &history, tokens, count, &out);
    for (int i = 0; i < out.count; i += 1) {
      printf("%s\n", out.rows[i]);
    }
  }
  return 0;
}
