#include "common.h"

void ops_resource_tail(const State *state, char *out, size_t cap) {
  snprintf(out, cap, "food=%" PRId64 " wood=%" PRId64 " stone=%" PRId64 " gold=%" PRId64,
           state->res.food, state->res.wood, state->res.stone, state->res.gold);
}

static int64_t ops_cap_add(int64_t current, int64_t gain) {
  int64_t total = current + gain;
  if (total > RES_CAP) {
    return RES_CAP;
  }
  return total;
}

void ops_add_resources(State *state, Resources gains) {
  state->res.food = ops_cap_add(state->res.food, gains.food);
  state->res.wood = ops_cap_add(state->res.wood, gains.wood);
  state->res.stone = ops_cap_add(state->res.stone, gains.stone);
  state->res.gold = ops_cap_add(state->res.gold, gains.gold);
}

static bool ops_afford(const State *state, const Resources *cost) {
  return state->res.food >= cost->food && state->res.wood >= cost->wood &&
         state->res.stone >= cost->stone && state->res.gold >= cost->gold;
}

static void ops_pay(State *state, const Resources *cost) {
  state->res.food -= cost->food;
  state->res.wood -= cost->wood;
  state->res.stone -= cost->stone;
  state->res.gold -= cost->gold;
}

static void ops_refresh(OpsContext *ctx, int famine) {
  ctx->state->happiness = dom_happiness(ctx->registry, famine);
}

StatusCode ops_build(OpsContext *ctx, const char *id, const char *type, char *line, size_t cap) {
  State *state = ctx->state;
  Registry *reg = ctx->registry;
  if (reg->count >= MAX_STRUCTURES) {
    return ST_RANGE;
  }
  if (reg_has(reg, id)) {
    return ST_ALREADY;
  }
  Resources cost;
  dom_scaled_cost(type, 1, &cost);
  if (!ops_afford(state, &cost)) {
    return ST_INSUFFICIENT;
  }
  ops_pay(state, &cost);
  Structure st;
  dom_new_structure(&st, id, type, 1);
  StatusCode status = reg_add(reg, &st);
  if (status != ST_OK) {
    return status;
  }
  ops_refresh(ctx, 0);
  char tail[MAX_LINE];
  ops_resource_tail(state, tail, sizeof(tail));
  snprintf(line, cap, "BUILD id=%s type=%s level=1 turn=%" PRId64 " %s", id, type, state->turn,
           tail);
  return ST_OK;
}

StatusCode ops_upgrade(OpsContext *ctx, const char *id, char *line, size_t cap) {
  State *state = ctx->state;
  StatusCode status = ST_OK;
  Structure *st = reg_get(ctx->registry, id, &status);
  if (st == NULL) {
    return status;
  }
  if (st->level >= MAX_LEVEL) {
    return ST_RANGE;
  }
  Resources cost;
  dom_scaled_cost(st->type, st->level + 1, &cost);
  if (!ops_afford(state, &cost)) {
    return ST_INSUFFICIENT;
  }
  ops_pay(state, &cost);
  st->level += 1;
  ops_refresh(ctx, 0);
  char tail[MAX_LINE];
  ops_resource_tail(state, tail, sizeof(tail));
  snprintf(line, cap, "UPGRADE id=%s level=%d turn=%" PRId64 " %s", id, st->level, state->turn,
           tail);
  return ST_OK;
}

StatusCode ops_demolish(OpsContext *ctx, const char *id, char *line, size_t cap) {
  State *state = ctx->state;
  StatusCode status = ST_OK;
  Structure *st = reg_get(ctx->registry, id, &status);
  if (st == NULL) {
    return status;
  }
  Resources base;
  dom_base_cost(st->type, &base);
  Resources refund;
  refund.food = base.food * st->level / 2;
  refund.wood = base.wood * st->level / 2;
  refund.stone = base.stone * st->level / 2;
  refund.gold = base.gold * st->level / 2;
  status = reg_remove(ctx->registry, id);
  if (status != ST_OK) {
    return status;
  }
  ops_add_resources(state, refund);
  ops_refresh(ctx, 0);
  char tail[MAX_LINE];
  ops_resource_tail(state, tail, sizeof(tail));
  snprintf(line, cap,
           "DEMOLISH id=%s refund_food=%" PRId64 " refund_wood=%" PRId64
           " refund_stone=%" PRId64 " refund_gold=%" PRId64 " turn=%" PRId64 " %s",
           id, refund.food, refund.wood, refund.stone, refund.gold, state->turn, tail);
  return ST_OK;
}

StatusCode ops_tick(OpsContext *ctx, int turns, char (*lines)[MAX_LINE], int *nlines) {
  State *state = ctx->state;
  Registry *reg = ctx->registry;
  int n = 1;
  for (int step = 0; step < turns; step++) {
    for (int i = 0; i < reg->count; i++) {
      Resources gains;
      dom_production(&reg->items[i], state->era, &gains);
      ops_add_resources(state, gains);
    }
    int64_t need = (dom_population(reg) + 2) / 4;
    int famine = 0;
    if (state->res.food < need) {
      famine = 1;
      state->res.food = 0;
    } else {
      state->res.food -= need;
    }
    state->turn += 1;
    ops_refresh(ctx, famine);
    if (famine == 1 && n < MAX_RESULT_LINES) {
      snprintf(lines[n], MAX_LINE, "EVENT turn=%" PRId64 " kind=famine need=%" PRId64,
               state->turn, need);
      n++;
    }
    int next = dom_era_after_score(state->era, dom_civ_score(reg, state));
    if (next != state->era) {
      state->era = next;
      if (n < MAX_RESULT_LINES) {
        snprintf(lines[n], MAX_LINE, "EVENT turn=%" PRId64 " kind=era era=%s", state->turn,
                 dom_era_name(state->era));
        n++;
      }
    }
  }
  snprintf(lines[0], MAX_LINE,
           "TICK turn=%" PRId64 " era=%s food=%" PRId64 " wood=%" PRId64 " stone=%" PRId64
           " gold=%" PRId64 " population=%" PRId64 " happiness=%" PRId64 " score=%" PRId64,
           state->turn, dom_era_name(state->era), state->res.food, state->res.wood,
           state->res.stone, state->res.gold, dom_population(reg), state->happiness,
           dom_civ_score(reg, state));
  *nlines = n;
  return ST_OK;
}
