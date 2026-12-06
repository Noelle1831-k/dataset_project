#include "app.h"

static int parse_bounded(const char *tok, int low, int high, int *out, const char **err) {
  long long value = 0;
  if (!parse_int_token(tok, &value)) {
    *err = "ERR ARG";
    return 0;
  }
  if (value < low || value > high) {
    *err = "ERR RANGE";
    return 0;
  }
  *out = (int)value;
  return 1;
}

static void emit_outcome(const Outcome *out) {
  printf("%s\n", out->text);
}

static void handle_add(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
  if (count != 5) {
    printf("ERR SYNTAX\n");
    return;
  }
  const char *sid = tokens[1];
  const char *name = tokens[2];
  if (!is_ident(sid, 8) || !is_ident(name, 12)) {
    printf("ERR ARG\n");
    return;
  }
  int root = 0;
  const char *err = NULL;
  if (!parse_bounded(tokens[3], 0, 11, &root, &err)) {
    printf("%s\n", err);
    return;
  }
  int degrees[DEGREE_CAPACITY];
  int deg_count = 0;
  if (!parse_degrees_token(tokens[4], degrees, &deg_count)) {
    printf("ERR ARG\n");
    return;
  }
  if (!check_degrees(degrees, deg_count)) {
    printf("ERR RANGE\n");
    return;
  }
  Outcome out = mutation_add(store, sid, name, root, degrees, deg_count);
  if (out.ok) {
    history_push(history, &out.record);
  }
  emit_outcome(&out);
}

static void handle_del(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
  if (count != 2) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (!is_ident(tokens[1], 8)) {
    printf("ERR ARG\n");
    return;
  }
  Outcome out = mutation_del(store, tokens[1]);
  if (out.ok) {
    history_push(history, &out.record);
  }
  emit_outcome(&out);
}

static void handle_transpose(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
  if (count != 3) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (!is_ident(tokens[1], 8)) {
    printf("ERR ARG\n");
    return;
  }
  int delta = 0;
  const char *err = NULL;
  if (!parse_bounded(tokens[2], -11, 11, &delta, &err)) {
    printf("%s\n", err);
    return;
  }
  Outcome out = mutation_transpose(store, tokens[1], delta);
  if (out.ok) {
    history_push(history, &out.record);
  }
  emit_outcome(&out);
}

static void handle_play(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
  if (count != 3) {
    printf("ERR SYNTAX\n");
    return;
  }
  if (!is_ident(tokens[1], 8)) {
    printf("ERR ARG\n");
    return;
  }
  int n = 0;
  const char *err = NULL;
  if (!parse_bounded(tokens[2], 1, 32, &n, &err)) {
    printf("%s\n", err);
    return;
  }
  Outcome out = mutation_play(store, tokens[1], n);
  if (out.ok) {
    history_push(history, &out.record);
  }
  emit_outcome(&out);
}

static void handle_list(Store *store, char tokens[][TOKEN_LEN], int count) {
  if (count != 3) {
    printf("ERR SYNTAX\n");
    return;
  }
  int low = 0;
  int high = 0;
  const char *err = NULL;
  if (!parse_bounded(tokens[1], 3, 8, &low, &err)) {
    printf("%s\n", err);
    return;
  }
  if (!parse_bounded(tokens[2], 3, 8, &high, &err)) {
    printf("%s\n", err);
    return;
  }
  if (low > high) {
    printf("ERR RANGE\n");
    return;
  }
  list_scales(store, low, high);
}

static void handle_top(Store *store, char tokens[][TOKEN_LEN], int count) {
  if (count != 2) {
    printf("ERR SYNTAX\n");
    return;
  }
  int k = 0;
  const char *err = NULL;
  if (!parse_bounded(tokens[1], 1, 10, &k, &err)) {
    printf("%s\n", err);
    return;
  }
  top_k(store, k);
}

static void handle_undo(Store *store, History *history, char tokens[][TOKEN_LEN], int count) {
  if (count != 2) {
    printf("ERR SYNTAX\n");
    return;
  }
  int steps = 0;
  const char *err = NULL;
  if (!parse_bounded(tokens[1], 1, 64, &steps, &err)) {
    printf("%s\n", err);
    return;
  }
  int applied = history_undo(history, store, steps);
  printf("UNDO %d %d\n", applied, history->count);
}

static int dispatch(Store *store, History *history, char tokens[][TOKEN_LEN], int count, int *quit) {
  const char *cmd = tokens[0];
  if (strcmp(cmd, "QUIT") == 0) {
    *quit = 1;
    return 1;
  }
  if (strcmp(cmd, "STATS") == 0) {
    if (count != 1) {
      printf("ERR SYNTAX\n");
    } else {
      print_stats(store);
    }
    return 1;
  }
  if (strcmp(cmd, "ADD") == 0) {
    handle_add(store, history, tokens, count);
  } else if (strcmp(cmd, "DEL") == 0) {
    handle_del(store, history, tokens, count);
  } else if (strcmp(cmd, "TRANSPOSE") == 0) {
    handle_transpose(store, history, tokens, count);
  } else if (strcmp(cmd, "PLAY") == 0) {
    handle_play(store, history, tokens, count);
  } else if (strcmp(cmd, "LIST") == 0) {
    handle_list(store, tokens, count);
  } else if (strcmp(cmd, "TOP") == 0) {
    handle_top(store, tokens, count);
  } else if (strcmp(cmd, "UNDO") == 0) {
    handle_undo(store, history, tokens, count);
  } else {
    printf("ERR UNKNOWN_CMD\n");
  }
  return 1;
}

int main(void) {
  Store store;
  History history;
  store_init(&store);
  history_init(&history);
  char line[4096];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int count = tokenize(line, tokens, MAX_TOKENS);
    if (count == 0) {
      continue;
    }
    int quit = 0;
    dispatch(&store, &history, tokens, count, &quit);
    if (quit) {
      return 0;
    }
  }
  return 0;
}
