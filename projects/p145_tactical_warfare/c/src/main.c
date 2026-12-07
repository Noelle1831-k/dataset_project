#include "app.h"

void cmd_init(Battlefield *bf, History *hist, const Tokens *tokens) {
  if (tokens->count != 4) {
    printf("ERR ARGS\n");
    return;
  }
  long long width = 0;
  long long height = 0;
  long long cap = 0;
  if (!parse_uint(tokens->items[1], &width) ||
      !parse_uint(tokens->items[2], &height) ||
      !parse_uint(tokens->items[3], &cap)) {
    printf("ERR ARGS\n");
    return;
  }
  if (width < 1 || width > 200 || height < 1 || height > 200) {
    printf("ERR RANGE\n");
    return;
  }
  if (cap < 1 || cap > 64) {
    printf("ERR RANGE\n");
    return;
  }
  bf_reset(bf, (int)width, (int)height, (int)cap, true);
  hist_clear(hist);
  printf("OK %lld %lld\n", width, height);
}

void dispatch(Battlefield *bf, History *hist, const Tokens *tokens) {
  const char *cmd = tokens->items[0];
  if (strcmp(cmd, "INIT") == 0) {
    cmd_init(bf, hist, tokens);
    return;
  }
  if (!bf->initialized) {
    printf("ERR NO_INIT\n");
    return;
  }
  if (strcmp(cmd, "RECRUIT") == 0) {
    MutResult res = recruit_unit(bf, tokens);
    if (res.has_record) {
      hist_push(hist, &res.record);
    }
    printf("%s\n", res.line);
    return;
  }
  if (strcmp(cmd, "MOVE") == 0) {
    MutResult res = move_unit(bf, tokens);
    if (res.has_record) {
      hist_push(hist, &res.record);
    }
    printf("%s\n", res.line);
    return;
  }
  if (strcmp(cmd, "ACT") == 0) {
    MutResult res = act_unit(bf, tokens);
    if (res.has_record) {
      hist_push(hist, &res.record);
    }
    printf("%s\n", res.line);
    return;
  }
  if (strcmp(cmd, "UNDO") == 0) {
    if (tokens->count != 1) {
      printf("ERR ARGS\n");
      return;
    }
    hist_undo(bf, hist);
    return;
  }
  if (strcmp(cmd, "QUERY") == 0) {
    query_scan(bf, tokens);
    return;
  }
  if (strcmp(cmd, "RANK") == 0) {
    rank_units(bf, tokens);
    return;
  }
  if (strcmp(cmd, "STATS") == 0) {
    if (tokens->count != 1) {
      printf("ERR ARGS\n");
      return;
    }
    analytics_stats(bf);
    return;
  }
  printf("ERR BAD_CMD\n");
}

int run(void) {
  static Battlefield bf;
  static History hist;
  char line[MAX_LINE];
  bf_init(&bf);
  hist_clear(&hist);
  while (fgets(line, sizeof(line), stdin) != NULL) {
    Tokens tokens;
    tokenize_line(line, &tokens);
    if (tokens.count == 0) {
      continue;
    }
    if (strcmp(tokens.items[0], "QUIT") == 0) {
      break;
    }
    dispatch(&bf, &hist, &tokens);
  }
  return 0;
}

int main(void) {
  return run();
}
