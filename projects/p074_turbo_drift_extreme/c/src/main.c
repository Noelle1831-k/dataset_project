#include "app.h"

#define OUT_LINES (MAX_CARS + 4)

static int fail(char lines[][LINE_LEN], const char *code) {
  snprintf(lines[0], LINE_LEN, "ERR %s", code);
  return 1;
}

static int handle_init(World *world, const Tokens *tokens, char lines[][LINE_LEN]) {
  if (tokens->count != 3) {
    return fail(lines, "BAD_ARGS");
  }
  int grip = 0;
  int power = 0;
  if (!parse_int(tokens->items[1], &grip) || !parse_int(tokens->items[2], &power)) {
    return fail(lines, "BAD_ARGS");
  }
  if (!in_range(grip, 1, 100) || !in_range(power, 1, 100)) {
    return fail(lines, "BAD_ARGS");
  }
  reset_world(world, grip, power);
  snprintf(lines[0], LINE_LEN, "OK INIT");
  return 1;
}

static int handle_add(World *world, const Tokens *tokens, char lines[][LINE_LEN]) {
  if (tokens->count != 5) {
    return fail(lines, "BAD_ARGS");
  }
  int cid = 0;
  int grip = 0;
  int power = 0;
  char name[NAME_LEN];
  if (!parse_id(tokens->items[1], &cid) || !parse_word(tokens->items[2], 12, name)) {
    return fail(lines, "BAD_ARGS");
  }
  if (!parse_int(tokens->items[3], &grip) || !parse_int(tokens->items[4], &power)) {
    return fail(lines, "BAD_ARGS");
  }
  if (!in_range(grip, 1, 100) || !in_range(power, 1, 100)) {
    return fail(lines, "BAD_ARGS");
  }
  if (find_car(world, cid) >= 0) {
    return fail(lines, "DUP_ID");
  }
  record_history(world);
  const char *code = add_car(world, cid, name, grip, power);
  if (code != NULL) {
    world->hist_len -= 1;
    return fail(lines, code);
  }
  snprintf(lines[0], LINE_LEN, "OK ADD %d", cid);
  return 1;
}

static int handle_drift(World *world, const Tokens *tokens, char lines[][LINE_LEN]) {
  if (tokens->count != 4) {
    return fail(lines, "BAD_ARGS");
  }
  int cid = 0;
  int tier = 0;
  int quality = 0;
  if (!parse_id(tokens->items[1], &cid) || !parse_int(tokens->items[2], &tier) ||
      !parse_int(tokens->items[3], &quality)) {
    return fail(lines, "BAD_ARGS");
  }
  if (!valid_tier(tier) || !in_range(quality, 1, 100)) {
    return fail(lines, "BAD_ARGS");
  }
  int idx = find_car(world, cid);
  if (idx < 0) {
    return fail(lines, "NO_CAR");
  }
  Car *car = &world->cars[idx];
  if (car->state == STATE_SPIN) {
    return fail(lines, "SPUN");
  }
  record_history(world);
  int gain = apply_drift(world, car, tier, quality);
  snprintf(lines[0], LINE_LEN, "OK DRIFT %d %d %d", cid, gain, car->combo);
  return 1;
}

static int handle_step(World *world, const Tokens *tokens, char lines[][LINE_LEN]) {
  if (tokens->count != 2) {
    return fail(lines, "BAD_ARGS");
  }
  int n = 0;
  if (!parse_int(tokens->items[1], &n) || !in_range(n, 1, MAX_STEP)) {
    return fail(lines, "BAD_ARGS");
  }
  record_history(world);
  int tick = step_world(world, n);
  snprintf(lines[0], LINE_LEN, "OK STEP %d", tick);
  return 1;
}

static int handle_undo(World *world, const Tokens *tokens, char lines[][LINE_LEN]) {
  if (tokens->count != 2) {
    return fail(lines, "BAD_ARGS");
  }
  int k = 0;
  if (!parse_int(tokens->items[1], &k) || !in_range(k, 1, MAX_UNDO)) {
    return fail(lines, "BAD_ARGS");
  }
  if (history_depth(world) == 0) {
    return fail(lines, "UNDO_EMPTY");
  }
  const char *code = undo_last(world, k);
  if (code != NULL) {
    return fail(lines, code);
  }
  snprintf(lines[0], LINE_LEN, "OK UNDO %d", k);
  return 1;
}

static int handle_query(World *world, const Tokens *tokens, char lines[][LINE_LEN]) {
  if (tokens->count != 2) {
    return fail(lines, "BAD_ARGS");
  }
  if (strcmp(tokens->items[1], "ALL") == 0) {
    return query_all(world, lines, OUT_LINES);
  }
  int cid = 0;
  if (!parse_id(tokens->items[1], &cid)) {
    return fail(lines, "BAD_ARGS");
  }
  if (!query_one(world, cid, lines[0])) {
    return fail(lines, "NO_CAR");
  }
  return 1;
}

static int handle_rank(World *world, const Tokens *tokens, char lines[][LINE_LEN]) {
  int top = DEFAULT_TOP;
  if (tokens->count > 2) {
    return fail(lines, "BAD_ARGS");
  }
  if (tokens->count == 2) {
    if (!parse_int(tokens->items[1], &top) || !in_range(top, 1, MAX_TOP)) {
      return fail(lines, "BAD_ARGS");
    }
  }
  return rank_lines(world, top, lines, OUT_LINES);
}

static int handle_stats(World *world, const Tokens *tokens, char lines[][LINE_LEN]) {
  if (tokens->count != 1) {
    return fail(lines, "BAD_ARGS");
  }
  return stats_lines(world, lines, OUT_LINES);
}

int dispatch(World *world, const Tokens *tokens, char lines[][LINE_LEN], int *stop) {
  const char *cmd = tokens->items[0];
  int kind = 0;
  *stop = 0;
  if (strcmp(cmd, "INIT") == 0) {
    return handle_init(world, tokens, lines);
  }
  if (strcmp(cmd, "QUIT") == 0) {
    *stop = 1;
    return 0;
  } else if (strcmp(cmd, "ADD_CAR") == 0) {
    kind = 1;
  } else if (strcmp(cmd, "DRIFT") == 0) {
    kind = 2;
  } else if (strcmp(cmd, "STEP") == 0) {
    kind = 3;
  } else if (strcmp(cmd, "UNDO") == 0) {
    kind = 4;
  } else if (strcmp(cmd, "QUERY") == 0) {
    kind = 5;
  } else if (strcmp(cmd, "RANK") == 0) {
    kind = 6;
  } else if (strcmp(cmd, "STATS") == 0) {
    kind = 7;
  } else {
    return fail(lines, "UNKNOWN");
  }
  if (!world->init) {
    return fail(lines, "NO_INIT");
  }
  if (kind == 1) {
    return handle_add(world, tokens, lines);
  } else if (kind == 2) {
    return handle_drift(world, tokens, lines);
  } else if (kind == 3) {
    return handle_step(world, tokens, lines);
  } else if (kind == 4) {
    return handle_undo(world, tokens, lines);
  } else if (kind == 5) {
    return handle_query(world, tokens, lines);
  } else if (kind == 6) {
    return handle_rank(world, tokens, lines);
  }
  return handle_stats(world, tokens, lines);
}

int main(void) {
  World world;
  make_world(&world);
  char raw[512];
  char lines[OUT_LINES][LINE_LEN];
  while (fgets(raw, (int)sizeof(raw), stdin) != NULL) {
    Tokens tokens;
    if (tokenize(raw, &tokens) == 0) {
      continue;
    }
    int stop = 0;
    int total = dispatch(&world, &tokens, lines, &stop);
    for (int i = 0; i < total; i += 1) {
      printf("%s\n", lines[i]);
    }
    if (stop) {
      break;
    }
  }
  return 0;
}
