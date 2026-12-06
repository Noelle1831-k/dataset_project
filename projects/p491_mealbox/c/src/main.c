#include "app.h"

/* Command router and the single stdin -> stdout execution loop. */

static void emit_error(const char *code) {
  printf("ERR %s\n", code);
}

static void dispatch_dish(State *state, const Tokens *toks) {
  const char *code = add_dish(state, toks);
  if (code != NULL) {
    emit_error(code);
    return;
  }
  long long id = 0;
  parse_int_token(toks->items[1], &id);
  printf("OK DISH %lld\n", id);
}

static void dispatch_box(State *state, const Tokens *toks) {
  const char *code = add_box(state, toks);
  if (code != NULL) {
    emit_error(code);
    return;
  }
  long long id = 0;
  parse_int_token(toks->items[1], &id);
  printf("OK BOX %lld\n", id);
}

static void dispatch_pick(State *state, const Tokens *toks, const char *cmd) {
  const char *code = NULL;
  if (strcmp(cmd, "PICK") == 0) {
    code = pick_dish(state, toks);
  } else {
    code = drop_dish(state, toks);
  }
  if (code != NULL) {
    emit_error(code);
    return;
  }
  long long box_id = 0;
  long long dish_id = 0;
  parse_int_token(toks->items[1], &box_id);
  parse_int_token(toks->items[2], &dish_id);
  Box *box = find_box(state, box_id);
  printf("OK %s %d %lld %d\n", cmd, box->id, dish_id, box->pick_count);
}

static void dispatch_confirm(State *state, const Tokens *toks) {
  const char *code = confirm_box(state, toks);
  if (code != NULL) {
    emit_error(code);
    return;
  }
  long long box_id = 0;
  parse_int_token(toks->items[1], &box_id);
  Box *box = find_box(state, box_id);
  long long discount = box->subtotal - box->total;
  printf("OK CONFIRM %d subtotal=%lld discount=%lld total=%lld prep=%d slot=%d\n",
         box->id, box->subtotal, discount, box->total, box->prep, box->slot);
}

static void dispatch_cancel(State *state, const Tokens *toks) {
  const char *code = cancel_box(state, toks);
  if (code != NULL) {
    emit_error(code);
    return;
  }
  long long box_id = 0;
  parse_int_token(toks->items[1], &box_id);
  printf("OK CANCEL %lld\n", box_id);
}

static void dispatch_undo(State *state, const Tokens *toks) {
  if (!check_arity(toks, 1)) {
    emit_error("ARGS");
    return;
  }
  const char *kind = undo_last(state);
  if (kind == NULL) {
    emit_error("NOUNDO");
    return;
  }
  printf("OK UNDO %s\n", kind);
}

static void dispatch_list(State *state, const Tokens *toks) {
  if (!check_arity(toks, 2)) {
    emit_error("ARGS");
    return;
  }
  int status = resolve_status(toks->items[1]);
  if (status == -2) {
    emit_error("ARGS");
    return;
  }
  Box *rows[MAX_BOXES];
  int count = select_boxes(state, status, rows, MAX_BOXES);
  if (count == 0) {
    printf("EMPTY\n");
    return;
  }
  int i = 0;
  while (i < count) {
    char row[160];
    format_box_row(rows[i], row, sizeof(row));
    printf("%s\n", row);
    i += 1;
  }
}

static void dispatch_rank(State *state, const Tokens *toks) {
  if (!check_arity(toks, 2)) {
    emit_error("ARGS");
    return;
  }
  long long limit = 0;
  if (!parse_int_token(toks->items[1], &limit)) {
    emit_error("ARGS");
    return;
  }
  if (limit < RANK_MIN || limit > RANK_MAX) {
    emit_error("RANGE");
    return;
  }
  Box *rows[MAX_BOXES];
  int count = rank_confirmed(state, (int)limit, rows, MAX_BOXES);
  if (count == 0) {
    printf("EMPTY\n");
    return;
  }
  int position = 0;
  while (position < count) {
    printf("%d %d %lld\n", position + 1, rows[position]->id,
           rows[position]->total);
    position += 1;
  }
}

static void dispatch_stats(State *state, const Tokens *toks) {
  if (!check_arity(toks, 1)) {
    emit_error("ARGS");
    return;
  }
  char line1[160];
  char line2[200];
  char line3[160];
  format_stats(state, line1, sizeof(line1), line2, sizeof(line2), line3,
               sizeof(line3));
  printf("%s\n%s\n%s\n", line1, line2, line3);
}

static void dispatch(State *state, const Tokens *toks) {
  const char *cmd = toks->items[0];
  if (strcmp(cmd, "DISH") == 0) {
    dispatch_dish(state, toks);
  } else if (strcmp(cmd, "BOX") == 0) {
    dispatch_box(state, toks);
  } else if (strcmp(cmd, "PICK") == 0 || strcmp(cmd, "DROP") == 0) {
    dispatch_pick(state, toks, cmd);
  } else if (strcmp(cmd, "CONFIRM") == 0) {
    dispatch_confirm(state, toks);
  } else if (strcmp(cmd, "CANCEL") == 0) {
    dispatch_cancel(state, toks);
  } else if (strcmp(cmd, "UNDO") == 0) {
    dispatch_undo(state, toks);
  } else if (strcmp(cmd, "LIST") == 0) {
    dispatch_list(state, toks);
  } else if (strcmp(cmd, "RANK") == 0) {
    dispatch_rank(state, toks);
  } else if (strcmp(cmd, "STATS") == 0) {
    dispatch_stats(state, toks);
  } else {
    emit_error("CMD");
  }
}

int main(void) {
  State state;
  init_state(&state);
  char line[4096];
  while (fgets(line, sizeof(line), stdin) != NULL) {
    Tokens toks;
    int count = split_command(line, &toks);
    if (count == 0) {
      continue;
    }
    if (strcmp(toks.items[0], "QUIT") == 0) {
      break;
    }
    dispatch(&state, &toks);
  }
  return 0;
}
