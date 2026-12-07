#include "common.h"

static void dom_zero(Resources *out) {
  out->food = 0;
  out->wood = 0;
  out->stone = 0;
  out->gold = 0;
}

const char *dom_era_name(int era) {
  if (era == 2) {
    return "bronze";
  }
  if (era == 3) {
    return "iron";
  }
  return "stone";
}

int64_t dom_clamp(int64_t value, int64_t lo, int64_t hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}

bool dom_is_type(const char *type) {
  return strcmp(type, "housing") == 0 || strcmp(type, "temple") == 0 ||
         strcmp(type, "marketplace") == 0;
}

void dom_new_state(State *state, int era, Resources res) {
  state->turn = 0;
  state->era = era;
  state->res = res;
  state->happiness = 50;
}

void dom_new_structure(Structure *out, const char *id, const char *type, int level) {
  memset(out, 0, sizeof(*out));
  snprintf(out->id, sizeof(out->id), "%s", id);
  snprintf(out->type, sizeof(out->type), "%s", type);
  out->level = level;
}

void dom_base_cost(const char *type, Resources *out) {
  dom_zero(out);
  if (strcmp(type, "housing") == 0) {
    out->food = 10;
    out->wood = 20;
    out->stone = 5;
  } else if (strcmp(type, "temple") == 0) {
    out->wood = 15;
    out->stone = 25;
    out->gold = 10;
  } else {
    out->wood = 30;
    out->gold = 15;
  }
}

void dom_scaled_cost(const char *type, int multiplier, Resources *out) {
  Resources base;
  dom_base_cost(type, &base);
  out->food = base.food * multiplier;
  out->wood = base.wood * multiplier;
  out->stone = base.stone * multiplier;
  out->gold = base.gold * multiplier;
}

void dom_production(const Structure *st, int era, Resources *out) {
  Resources base;
  dom_zero(&base);
  if (strcmp(st->type, "housing") == 0) {
    base.food = 4;
  } else if (strcmp(st->type, "temple") == 0) {
    base.gold = 3;
  } else {
    base.wood = 2;
    base.gold = 4;
  }
  int64_t bp = 10000;
  if (era == 2) {
    bp = 11500;
  } else if (era == 3) {
    bp = 13000;
  }
  out->food = base.food * st->level * bp / 10000;
  out->wood = base.wood * st->level * bp / 10000;
  out->stone = base.stone * st->level * bp / 10000;
  out->gold = base.gold * st->level * bp / 10000;
}

int64_t dom_output_total(const Structure *st, int era) {
  Resources gains;
  dom_production(st, era, &gains);
  return gains.food + gains.wood + gains.stone + gains.gold;
}

int64_t dom_structure_value(const Structure *st) {
  int64_t unit = 18;
  if (strcmp(st->type, "housing") == 0) {
    unit = 12;
  } else if (strcmp(st->type, "temple") == 0) {
    unit = 20;
  }
  return unit * st->level;
}

int64_t dom_population(const Registry *reg) {
  int64_t total = 0;
  for (int i = 0; i < reg->count; i++) {
    const Structure *st = &reg->items[i];
    int64_t capacity = 5;
    if (strcmp(st->type, "housing") == 0) {
      capacity = 10;
    } else if (strcmp(st->type, "temple") == 0) {
      capacity = 3;
    }
    total += capacity * st->level;
  }
  return total;
}

int64_t dom_happiness(const Registry *reg, int famine) {
  int64_t temples = 0;
  int64_t markets = 0;
  for (int i = 0; i < reg->count; i++) {
    if (strcmp(reg->items[i].type, "temple") == 0) {
      temples += reg->items[i].level;
    } else if (strcmp(reg->items[i].type, "marketplace") == 0) {
      markets += reg->items[i].level;
    }
  }
  int64_t base = 50 + temples * 6 + markets * 3 - (int64_t)famine * 10;
  int64_t crowded = dom_population(reg) - 40;
  if (crowded > 0) {
    base -= crowded / 10;
  }
  return dom_clamp(base, 0, 100);
}

int64_t dom_civ_score(const Registry *reg, const State *state) {
  int64_t value = 0;
  for (int i = 0; i < reg->count; i++) {
    value += dom_structure_value(&reg->items[i]);
  }
  int64_t treasury = state->res.food + state->res.wood + state->res.stone + state->res.gold;
  return value + treasury / 10 + state->happiness / 2;
}

int dom_era_after_score(int era, int64_t score) {
  if (era == 1 && score >= 250) {
    return 2;
  }
  if (era == 2 && score >= 700) {
    return 3;
  }
  return era;
}
