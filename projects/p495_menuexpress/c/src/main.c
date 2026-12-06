#include "app.h"

static void trim_first(const Tokens *src, Tokens *dst) {
  dst->count = src->count - 1;
  for (int i = 1; i < src->count; i += 1) {
    copy_field(dst->tok[i - 1], TOK_CAP, src->tok[i]);
  }
}

static void dispatch(State *st, History *hist, const char *cmd, const Tokens *args) {
  if (strcmp(cmd, "ADD_RESTAURANT") == 0) {
    cmd_add_restaurant(st, hist, args);
  } else if (strcmp(cmd, "ADD_DISH") == 0) {
    cmd_add_dish(st, hist, args);
  } else if (strcmp(cmd, "MENU_ADD") == 0) {
    cmd_menu_add(st, hist, args);
  } else if (strcmp(cmd, "MENU_DROP") == 0) {
    cmd_menu_drop(st, hist, args);
  } else if (strcmp(cmd, "MENU_SHOW") == 0) {
    cmd_menu_show(st, hist, args);
  } else if (strcmp(cmd, "SCHEDULE") == 0) {
    cmd_schedule(st, hist, args);
  } else if (strcmp(cmd, "RANK") == 0) {
    cmd_rank(st, hist, args);
  } else if (strcmp(cmd, "STATS") == 0) {
    cmd_stats(st, hist, args);
  } else if (strcmp(cmd, "UNDO") == 0) {
    cmd_undo(st, hist, args);
  } else {
    emit_err("UNKNOWN_CMD");
  }
}

int main(void) {
  State st;
  History hist;
  Tokens toks;
  Tokens args;
  char line[1024];
  state_init(&st);
  memset(&hist, 0, sizeof(History));
  while (fgets(line, sizeof(line), stdin) != NULL) {
    split_tokens(line, &toks);
    if (toks.count == 0) {
      continue;
    }
    if (strcmp(toks.tok[0], "QUIT") == 0) {
      break;
    }
    trim_first(&toks, &args);
    dispatch(&st, &hist, toks.tok[0], &args);
  }
  history_free(&hist);
  return 0;
}
