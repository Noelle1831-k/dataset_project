#include "common.h"

static const char *INIT_KEYS[] = {"budget", "target"};
static const char *BUILD_KEYS[] = {"id", "kind", "cost", "appeal", "capacity"};
static const char *UPDATE_KEYS[] = {"id", "appeal", "capacity"};
static const char *REMOVE_KEYS[] = {"id"};
static const char *TICK_KEYS[] = {"guests", "spend"};
static const char *ROLLBACK_KEYS[] = {"n"};

const char *ops_init(Ops *ops, const Tokens *tokens, char *out, size_t cap) {
  const char *err = lex_only(tokens, INIT_KEYS, 2);
  if (err == NULL) err = lex_require(tokens, INIT_KEYS, 2);
  if (err != NULL) return err;
  int64_t budget = 0, target = 0;
  if ((err = lex_int(lex_get(tokens, "budget"), 0, LIMIT_MAX, &budget)) != NULL) return err;
  if ((err = lex_int(lex_get(tokens, "target"), 0, LIMIT_MAX, &target)) != NULL) return err;
  State state = {0};
  state.budget = budget;
  state.target = target;
  ops->state = state;
  reg_clear(&ops->registry);
  ops->ready = true;
  snprintf(out, cap, "OK INIT budget=%" PRId64 " target=%" PRId64 " reputation=0 facilities=0 version=0", budget, target);
  return NULL;
}

const char *ops_build(Ops *ops, const Tokens *tokens, char *out, size_t cap) {
  const char *err = lex_only(tokens, BUILD_KEYS, 5);
  if (err == NULL) err = lex_require(tokens, BUILD_KEYS, 5);
  if (err != NULL) return err;
  char id[20], kind[16];
  if ((err = lex_id(lex_get(tokens, "id"), id)) != NULL) return err;
  if ((err = lex_kind(lex_get(tokens, "kind"), kind)) != NULL) return err;
  int64_t cost = 0, appeal = 0, capacity = 0;
  if ((err = lex_int(lex_get(tokens, "cost"), 0, LIMIT_MAX, &cost)) != NULL) return err;
  if ((err = lex_int(lex_get(tokens, "appeal"), 0, 1000, &appeal)) != NULL) return err;
  if ((err = lex_int(lex_get(tokens, "capacity"), 0, 10000, &capacity)) != NULL) return err;
  if (reg_get(&ops->registry, id) != NULL) return "DUP";
  if (cost > ops->state.budget) return "BUDGET";
  if (reg_add(&ops->registry, dom_make(id, kind, cost, appeal, capacity)) != ST_OK) return "FULL";
  ops->state.budget -= cost;
  snprintf(out, cap, "OK BUILD id=%s budget=%" PRId64 " facilities=%zu", id, ops->state.budget, reg_count(&ops->registry));
  return NULL;
}

const char *ops_update(Ops *ops, const Tokens *tokens, char *out, size_t cap) {
  const char *err = lex_only(tokens, UPDATE_KEYS, 3);
  if (err == NULL) err = lex_require(tokens, UPDATE_KEYS, 3);
  if (err != NULL) return err;
  char id[20];
  int64_t appeal = 0, capacity = 0;
  if ((err = lex_id(lex_get(tokens, "id"), id)) != NULL) return err;
  if ((err = lex_int(lex_get(tokens, "appeal"), 0, 1000, &appeal)) != NULL) return err;
  if ((err = lex_int(lex_get(tokens, "capacity"), 0, 10000, &capacity)) != NULL) return err;
  if (reg_update(&ops->registry, id, appeal, capacity) == NULL) return "NOTFOUND";
  snprintf(out, cap, "OK UPDATE id=%s appeal=%" PRId64 " capacity=%" PRId64, id, appeal, capacity);
  return NULL;
}

const char *ops_remove(Ops *ops, const Tokens *tokens, char *out, size_t cap) {
  const char *err = lex_only(tokens, REMOVE_KEYS, 1);
  if (err == NULL) err = lex_require(tokens, REMOVE_KEYS, 1);
  if (err != NULL) return err;
  char id[20];
  if ((err = lex_id(lex_get(tokens, "id"), id)) != NULL) return err;
  if (!reg_remove(&ops->registry, id)) return "NOTFOUND";
  snprintf(out, cap, "OK REMOVE id=%s facilities=%zu", id, reg_count(&ops->registry));
  return NULL;
}

const char *ops_tick(Ops *ops, const Tokens *tokens, char *out, size_t cap) {
  const char *err = lex_only(tokens, TICK_KEYS, 2);
  if (err == NULL) err = lex_require(tokens, TICK_KEYS, 2);
  if (err != NULL) return err;
  int64_t guests = 0, spend = 0;
  if ((err = lex_int(lex_get(tokens, "guests"), 0, LIMIT_MAX, &guests)) != NULL) return err;
  if ((err = lex_int(lex_get(tokens, "spend"), 0, LIMIT_MAX, &spend)) != NULL) return err;
  Registry *registry = &ops->registry;
  if (registry->n == 0) return "EMPTY";
  int64_t capacity = 0, appeal = 0, upkeep = 0;
  for (int i = 0; i < registry->n; ++i) {
    capacity += registry->items[i].capacity;
    appeal += registry->items[i].appeal;
    upkeep += registry->items[i].cost / 100 + 1;
  }
  int64_t served = guests < capacity ? guests : capacity;
  int64_t occupancy = capacity > 0 ? served * 10000 / capacity : 0;
  int64_t quality = (appeal / (int64_t)registry->n) * 10;
  int64_t satisfaction = (occupancy + quality) / 2;
  int64_t revenue = served * spend;
  int64_t profit = revenue - upkeep;
  ops->state.budget += profit;
  ops->state.reputation += satisfaction / 10;
  ops->state.ticks += 1;
  ops->state.guests += served;
  ops->state.revenue += revenue;
  snprintf(out, cap, "OK TICK served=%" PRId64 " revenue=%" PRId64 " profit=%" PRId64 " budget=%" PRId64 " reputation=%" PRId64 " status=%s",
           served, revenue, profit, ops->state.budget, ops->state.reputation, dom_status(&ops->state));
  return NULL;
}

const char *ops_rollback(Ops *ops, Journal *journal, const Tokens *tokens, char *out, size_t cap) {
  const char *err = lex_only(tokens, ROLLBACK_KEYS, 1);
  if (err == NULL) err = lex_require(tokens, ROLLBACK_KEYS, 1);
  if (err != NULL) return err;
  int64_t steps = 0;
  if ((err = lex_int(lex_get(tokens, "n"), 0, LIMIT_MAX, &steps)) != NULL) return err;
  Snapshot *snapshot = jrn_rollback(journal, steps);
  if (snapshot == NULL) return "ROLLBACK";
  dom_restore(&ops->state, &ops->registry, snapshot);
  snprintf(out, cap, "OK ROLLBACK n=%" PRId64 " version=%d facilities=%zu budget=%" PRId64,
           steps, jrn_version(journal), reg_count(&ops->registry), ops->state.budget);
  return NULL;
}
