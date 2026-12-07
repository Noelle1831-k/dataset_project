#include "app.h"

static State g_state;

static void emit_upper(char *dst, const char *src) {
  upper_copy(dst, src, MAX_TOKEN);
}

static void handle_init(State *st, char tokens[MAX_TOKENS][MAX_TOKEN], int ntok, char *out) {
  long long values[3];
  int index = 1;
  while (index <= 3) {
    if (index >= ntok) {
      snprintf(out, MAX_OUT, "ERR BAD_ARGS");
      return;
    }
    if (!parse_uint(tokens[index], 0, 1000000, &values[index - 1])) {
      snprintf(out, MAX_OUT, "ERR BAD_NUM");
      return;
    }
    index += 1;
  }
  if (ntok != 4) {
    snprintf(out, MAX_OUT, "ERR BAD_ARGS");
    return;
  }
  reset_state(st, values[0], values[1], values[2]);
  snprintf(out, MAX_OUT, "OK INIT");
}

static void handle_list(State *st, char tokens[MAX_TOKENS][MAX_TOKEN], int ntok, char *out) {
  int include_all = 0;
  if (ntok > 1) {
    char flag[MAX_TOKEN];
    emit_upper(flag, tokens[1]);
    if (ntok == 2 && strcmp(flag, "ALL") == 0) {
      include_all = 1;
    } else {
      snprintf(out, MAX_OUT, "ERR BAD_ARGS");
      return;
    }
  }
  print_list(st, include_all);
  out[0] = '\0';
}

static void handle_rank(State *st, char tokens[MAX_TOKENS][MAX_TOKEN], int ntok, char *out) {
  if (ntok != 2) {
    snprintf(out, MAX_OUT, "ERR BAD_ARGS");
    return;
  }
  long long k = 0;
  if (!parse_uint(tokens[1], 1, 100, &k)) {
    snprintf(out, MAX_OUT, "ERR BAD_NUM");
    return;
  }
  print_rank(st, (int)k);
  out[0] = '\0';
}

static void handle_command(State *st, char tokens[MAX_TOKENS][MAX_TOKEN], int ntok, char *out) {
  char verb[MAX_TOKEN];
  emit_upper(verb, tokens[0]);
  if (strcmp(verb, "QUIT") == 0) {
    snprintf(out, MAX_OUT, "QUIT");
    return;
  }
  if (strcmp(verb, "INIT") == 0) {
    handle_init(st, tokens, ntok, out);
    return;
  }
  if (!st->init) {
    snprintf(out, MAX_OUT, "ERR NO_INIT");
    return;
  }
  if (strcmp(verb, "BUILD") == 0 || strcmp(verb, "UPGRADE") == 0 ||
      strcmp(verb, "RAZE") == 0 || strcmp(verb, "STEP") == 0) {
    int expected = 2;
    if (strcmp(verb, "BUILD") == 0) {
      expected = 3;
    }
    if (ntok != expected) {
      snprintf(out, MAX_OUT, "ERR BAD_ARGS");
      return;
    }
    dispatch_mutation(st, verb, tokens, ntok, out);
    return;
  }
  if (strcmp(verb, "UNDO") == 0) {
    if (ntok != 1) {
      snprintf(out, MAX_OUT, "ERR BAD_ARGS");
      return;
    }
    undo_last(st, out);
    return;
  }
  if (strcmp(verb, "LIST") == 0) {
    handle_list(st, tokens, ntok, out);
    return;
  }
  if (strcmp(verb, "RANK") == 0) {
    handle_rank(st, tokens, ntok, out);
    return;
  }
  if (strcmp(verb, "STATS") == 0) {
    if (ntok != 1) {
      snprintf(out, MAX_OUT, "ERR BAD_ARGS");
      return;
    }
    print_stats(st);
    out[0] = '\0';
    return;
  }
  snprintf(out, MAX_OUT, "ERR UNKNOWN");
}

int main(void) {
  char line[MAX_LINE_LEN];
  char tokens[MAX_TOKENS][MAX_TOKEN];
  char out[MAX_OUT];
  g_state.init = 0;
  g_state.turn = 0;
  g_state.gold = 0;
  g_state.food = 0;
  g_state.faith = 0;
  g_state.famine = 0;
  g_state.next_id = 1;
  g_state.count = 0;
  g_state.hist_count = 0;
  while (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
    int ntok = tokenize_line(line, tokens);
    if (ntok == 0) {
      continue;
    }
    handle_command(&g_state, tokens, ntok, out);
    if (strcmp(out, "QUIT") == 0) {
      break;
    }
    if (out[0] != '\0') {
      printf("%s\n", out);
    }
  }
  return 0;
}
