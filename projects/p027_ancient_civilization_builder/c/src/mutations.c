#include "app.h"

static void tick_income(State *st) {
  int i = 0;
  while (i < st->count) {
    Item *item = &st->items[i];
    if (item->active) {
      if (item->kind == KIND_HOUSE) {
        st->gold += item->workers;
        st->food += (long long)item->workers * 2;
      } else if (item->kind == KIND_TEMPLE) {
        st->gold += 1;
        st->faith += item->workers;
      } else if (item->kind == KIND_MARKET) {
        st->gold += (long long)item->workers * 3;
      }
    }
    i += 1;
  }
}

static const char *check_resources(const State *st, int kind, char *out) {
  if (st->gold < COST_GOLD[kind]) {
    snprintf(out, MAX_OUT, "ERR NO_GOLD");
    return out;
  }
  if (st->faith < COST_FAITH[kind]) {
    snprintf(out, MAX_OUT, "ERR NO_FAITH");
    return out;
  }
  return NULL;
}

void format_build(State *st, int kind, int workers, char *out) {
  char err[MAX_OUT];
  if (check_resources(st, kind, err) != NULL) {
    snprintf(out, MAX_OUT, "%s", err);
    return;
  }
  st->gold -= COST_GOLD[kind];
  st->faith -= COST_FAITH[kind];
  Item *item = add_item(st, kind, workers);
  if (item == NULL) {
    snprintf(out, MAX_OUT, "ERR BAD_ARGS");
    return;
  }
  snprintf(out, MAX_OUT, "OK %d", item->id);
}

void format_upgrade(State *st, int id, char *out) {
  Item *item = find_item(st, id);
  if (item == NULL) {
    snprintf(out, MAX_OUT, "ERR NOT_FOUND");
    return;
  }
  if (!item->active) {
    snprintf(out, MAX_OUT, "ERR INACTIVE");
    return;
  }
  if (item->level >= 5) {
    snprintf(out, MAX_OUT, "ERR MAX_LEVEL");
    return;
  }
  long long cost = 15LL * item->level;
  if (st->gold < cost) {
    snprintf(out, MAX_OUT, "ERR NO_GOLD");
    return;
  }
  st->gold -= cost;
  item->level += 1;
  snprintf(out, MAX_OUT, "OK %d %d", item->id, item->level);
}

void format_raze(State *st, int id, char *out) {
  Item *item = find_item(st, id);
  if (item == NULL) {
    snprintf(out, MAX_OUT, "ERR NOT_FOUND");
    return;
  }
  if (!item->active) {
    snprintf(out, MAX_OUT, "ERR INACTIVE");
    return;
  }
  item->active = 0;
  snprintf(out, MAX_OUT, "OK %d", item->id);
}

void format_step(State *st, int ticks, char *out) {
  int t = 0;
  while (t < ticks) {
    st->turn += 1;
    tick_income(st);
    long long consumed = total_workers(st) / 2;
    st->food -= consumed;
    if (st->food < 0) {
      st->food = 0;
      st->famine += 1;
    }
    if (st->turn % 5 == 0) {
      st->faith = st->faith * 2;
    }
    st->gold = clamp_value(st->gold);
    st->food = clamp_value(st->food);
    st->faith = clamp_value(st->faith);
    t += 1;
  }
  snprintf(out, MAX_OUT, "OK %lld %lld %lld %lld", st->turn, st->gold, st->food, st->faith);
}

static void dispatch_build(State *st, char tokens[MAX_TOKENS][MAX_TOKEN], char *out) {
  int kind = kind_from_token(tokens[1]);
  if (kind < 0) {
    snprintf(out, MAX_OUT, "ERR BAD_KIND");
    return;
  }
  long long workers = 0;
  if (!parse_uint(tokens[2], 0, 99, &workers)) {
    snprintf(out, MAX_OUT, "ERR BAD_NUM");
    return;
  }
  push_history(st);
  format_build(st, kind, (int)workers, out);
  if (strncmp(out, "ERR ", 4) == 0) {
    discard_last(st);
  }
}

static void dispatch_id_command(State *st, char tokens[MAX_TOKENS][MAX_TOKEN], char *out, int raze) {
  long long id = 0;
  if (!parse_uint(tokens[1], 0, 100000000LL, &id)) {
    snprintf(out, MAX_OUT, "ERR BAD_NUM");
    return;
  }
  push_history(st);
  if (raze) {
    format_raze(st, (int)id, out);
  } else {
    format_upgrade(st, (int)id, out);
  }
  if (strncmp(out, "ERR ", 4) == 0) {
    discard_last(st);
  }
}

void dispatch_mutation(State *st, const char *verb, char tokens[MAX_TOKENS][MAX_TOKEN], int ntok, char *out) {
  (void)ntok;
  if (strcmp(verb, "BUILD") == 0) {
    dispatch_build(st, tokens, out);
    return;
  }
  if (strcmp(verb, "UPGRADE") == 0) {
    dispatch_id_command(st, tokens, out, 0);
    return;
  }
  if (strcmp(verb, "RAZE") == 0) {
    dispatch_id_command(st, tokens, out, 1);
    return;
  }
  if (strcmp(verb, "STEP") == 0) {
    long long ticks = 0;
    if (!parse_uint(tokens[1], 1, 100, &ticks)) {
      snprintf(out, MAX_OUT, "ERR BAD_NUM");
      return;
    }
    push_history(st);
    format_step(st, (int)ticks, out);
    return;
  }
  snprintf(out, MAX_OUT, "ERR UNKNOWN");
}
