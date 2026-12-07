#include "app.h"

static int dispatch(Tracker *tracker, char **tok, int ntok, LineList *out) {
  const char *name = tok[0];
  if (strcmp(name, "INIT") == 0) {
    if (!expect_arity((size_t)ntok, 1)) {
      return 0;
    }
    return reset_all(tracker, out);
  }
  if (strcmp(name, "ADD") == 0) {
    if (!expect_arity((size_t)ntok, 7)) {
      return 0;
    }
    return add_entry(tracker, tok, out);
  }
  if (strcmp(name, "UPD") == 0) {
    if (!expect_arity((size_t)ntok, 5)) {
      return 0;
    }
    return update_entry(tracker, tok, out);
  }
  if (strcmp(name, "DEL") == 0) {
    if (!expect_arity((size_t)ntok, 2)) {
      return 0;
    }
    return delete_entry(tracker, tok, out);
  }
  if (strcmp(name, "UNDO") == 0) {
    if (!expect_arity((size_t)ntok, 1)) {
      return 0;
    }
    return undo_last(tracker, out);
  }
  if (strcmp(name, "RANK") == 0) {
    if (ntok != 3 && ntok != 4) {
      set_error("ERR SYNTAX");
      return 0;
    }
    return rank_command(tracker, tok, out);
  }
  if (strcmp(name, "STATS") == 0) {
    if (!expect_arity((size_t)ntok, 2)) {
      return 0;
    }
    return stats_command(tracker, tok, out);
  }
  set_error("ERR UNKNOWN");
  return 0;
}

int main(void) {
  Tracker *tracker = new_tracker();
  if (tracker == NULL) {
    return 1;
  }
  char line[LINE_MAX_LEN];
  char *tokens[TOKEN_MAX + 1];
  while (fgets(line, (int)sizeof(line), stdin) != NULL) {
    int ntok = split_tokens(line, tokens, TOKEN_MAX);
    if (ntok == 0) {
      continue;
    }
    if (strcmp(tokens[0], "QUIT") == 0) {
      break;
    }
    tokens[ntok] = NULL;

    LineList out;
    lines_init(&out);
    int ok = dispatch(tracker, tokens, ntok, &out);
    if (!ok) {
      printf("%s\n", g_err);
    } else {
      size_t idx = 0;
      while (idx < out.count) {
        printf("%s\n", out.items[idx]);
        idx += 1;
      }
    }
    lines_free(&out);
  }
  free_tracker(tracker);
  return 0;
}
