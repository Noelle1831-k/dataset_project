#include "common.h"

static bool opt_int(const Pairs *pairs, const char *name, i64 fallback, i64 low,
                    i64 high, i64 *value) {
    const char *text = pairs_get(pairs, name);
    if (text == NULL) {
        *value = fallback;
        return true;
    }
    if (!lex_int(text, value) || *value < low || *value > high) {
        return false;
    }
    return true;
}

static void shortage(const Cost *cost, Out *out) {
    out_add(out, "ERR INSUFFICIENT need_gold=%" PRId64 " need_mana=%" PRId64
            " need_wood=%" PRId64 "\n", cost->gold, cost->mana, cost->wood);
}

static void state_line(const Engine *engine, Out *out, const char *prefix) {
    out_add(out, "%s tick=%" PRId64 " buildings=%d gold=%" PRId64
            " mana=%" PRId64 " wood=%" PRId64 " pop=%" PRId64
            " happy=%" PRId64 "\n", prefix, engine->state.tick,
            engine->registry.count, engine->state.gold, engine->state.mana,
            engine->state.wood, engine->state.population, engine->state.happiness);
}

static bool affordable(const TownState *state, const Cost *cost) {
    return state->gold >= cost->gold && state->mana >= cost->mana &&
           state->wood >= cost->wood;
}

void ops_reset(Engine *engine, const Pairs *pairs, Out *out) {
    i64 gold = 0, mana = 0, wood = 0, pop = 0, happy = 0;
    if (!opt_int(pairs, "gold", 1200, 0, 1000000, &gold) ||
        !opt_int(pairs, "mana", 900, 0, 1000000, &mana) ||
        !opt_int(pairs, "wood", 800, 0, 1000000, &wood) ||
        !opt_int(pairs, "pop", 20, 0, 100000, &pop) ||
        !opt_int(pairs, "happy", 5000, 0, 10000, &happy)) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    TownState fresh = {0, gold, mana, wood, pop, happy};
    engine->state = fresh;
    reg_reset(&engine->registry);
    jrn_clear(&engine->journal);
    engine->ready = true;
    state_line(engine, out, "INIT");
}

void ops_build(Engine *engine, const Pairs *pairs, Out *out) {
    char id[TOWN_ID_SIZE];
    char type[TOWN_TYPE_SIZE];
    i64 x = 0, y = 0, tier = 1;
    const char *id_text = pairs_get(pairs, "id");
    const char *type_text = pairs_get(pairs, "type");
    const char *x_text = pairs_get(pairs, "x");
    const char *y_text = pairs_get(pairs, "y");
    if (id_text == NULL || type_text == NULL || x_text == NULL || y_text == NULL ||
        !lex_id(id_text, id, sizeof(id)) ||
        !lex_type(type_text, type, sizeof(type)) ||
        !lex_int(x_text, &x) || !lex_int(y_text, &y) ||
        !opt_int(pairs, "tier", 1, 1, TOWN_MAX_TIER, &tier)) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    if (x < 0 || x >= TOWN_GRID || y < 0 || y >= TOWN_GRID) {
        out_add(out, "ERR OUT_OF_BOUNDS\n");
        return;
    }
    if (reg_find(&engine->registry, id) != NULL) {
        out_add(out, "ERR DUPLICATE id=%s\n", id);
        return;
    }
    if (reg_occupied(&engine->registry, x, y)) {
        out_add(out, "ERR OCCUPIED\n");
        return;
    }
    Cost cost = dom_build_cost(type, tier);
    if (!affordable(&engine->state, &cost)) {
        shortage(&cost, out);
        return;
    }
    jrn_capture(&engine->journal, "BUILD", &engine->state, &engine->registry);
    engine->state.gold -= cost.gold;
    engine->state.mana -= cost.mana;
    engine->state.wood -= cost.wood;
    Building item = dom_make_building(id, type, tier, x, y, engine->state.tick, cost);
    reg_add(&engine->registry, item);
    out_add(out, "BUILD id=%s type=%s tier=%" PRId64 " x=%" PRId64
            " y=%" PRId64 " cost_gold=%" PRId64 " cost_mana=%" PRId64
            " cost_wood=%" PRId64 "\n", id, type, tier, x, y, cost.gold,
            cost.mana, cost.wood);
}

void ops_upgrade(Engine *engine, const Pairs *pairs, Out *out) {
    char id[TOWN_ID_SIZE];
    const char *id_text = pairs_get(pairs, "id");
    if (id_text == NULL || !lex_id(id_text, id, sizeof(id))) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    Building *item = reg_find(&engine->registry, id);
    if (item == NULL) {
        out_add(out, "ERR NOT_FOUND id=%s\n", id);
        return;
    }
    if (item->tier >= TOWN_MAX_TIER) {
        out_add(out, "ERR MAX_TIER id=%s\n", id);
        return;
    }
    Cost cost = dom_upgrade_cost(item->type, item->tier + 1);
    if (!affordable(&engine->state, &cost)) {
        shortage(&cost, out);
        return;
    }
    jrn_capture(&engine->journal, "UPGRADE", &engine->state, &engine->registry);
    engine->state.gold -= cost.gold;
    engine->state.mana -= cost.mana;
    engine->state.wood -= cost.wood;
    item->tier++;
    item->invested_gold += cost.gold;
    item->invested_mana += cost.mana;
    item->invested_wood += cost.wood;
    out_add(out, "UPGRADE id=%s tier=%" PRId64 " cost_gold=%" PRId64
            " cost_mana=%" PRId64 " cost_wood=%" PRId64 "\n", id, item->tier,
            cost.gold, cost.mana, cost.wood);
}

void ops_demolish(Engine *engine, const Pairs *pairs, Out *out) {
    char id[TOWN_ID_SIZE];
    const char *id_text = pairs_get(pairs, "id");
    if (id_text == NULL || !lex_id(id_text, id, sizeof(id))) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    Building *item = reg_find(&engine->registry, id);
    if (item == NULL) {
        out_add(out, "ERR NOT_FOUND id=%s\n", id);
        return;
    }
    i64 refund_gold = item->invested_gold * 25 / 100;
    i64 refund_mana = item->invested_mana * 25 / 100;
    i64 refund_wood = item->invested_wood * 25 / 100;
    jrn_capture(&engine->journal, "DEMOLISH", &engine->state, &engine->registry);
    reg_remove(&engine->registry, id);
    engine->state.gold += refund_gold;
    engine->state.mana += refund_mana;
    engine->state.wood += refund_wood;
    out_add(out, "DEMOLISH id=%s refund_gold=%" PRId64 " refund_mana=%" PRId64
            " refund_wood=%" PRId64 "\n", id, refund_gold, refund_mana, refund_wood);
}

static void tick_once(Engine *engine) {
    i64 gold_prod = 0, mana_prod = 0, wood_prod = 0, joy = 0;
    i64 gold_upkeep = 0, mana_upkeep = 0;
    for (int index = 0; index < engine->registry.count; index++) {
        Building *item = &engine->registry.items[index];
        Rates rates = dom_rates(item);
        i64 upkeep_gold = 0, upkeep_mana = 0;
        dom_upkeep(item, &upkeep_gold, &upkeep_mana);
        gold_prod += rates.gold;
        mana_prod += rates.mana;
        wood_prod += rates.wood;
        joy += rates.joy;
        gold_upkeep += upkeep_gold;
        mana_upkeep += upkeep_mana;
    }
    engine->state.gold += gold_prod;
    engine->state.mana += mana_prod;
    engine->state.wood += wood_prod;
    i64 shortages = 0;
    if (engine->state.gold < gold_upkeep) {
        engine->state.gold = 0;
        shortages++;
    } else {
        engine->state.gold -= gold_upkeep;
    }
    if (engine->state.mana < mana_upkeep) {
        engine->state.mana = 0;
        shortages++;
    } else {
        engine->state.mana -= mana_upkeep;
    }
    i64 capacity = dom_capacity(&engine->registry);
    i64 overcrowded = engine->state.population - capacity;
    if (overcrowded < 0) {
        overcrowded = 0;
    }
    joy -= shortages * 120 + overcrowded * 40;
    engine->state.happiness += joy;
    if (engine->state.happiness < 0) {
        engine->state.happiness = 0;
    }
    if (engine->state.happiness > 10000) {
        engine->state.happiness = 10000;
    }
    if (shortages > 0) {
        if (engine->state.population > 0) {
            engine->state.population--;
        }
    } else if (engine->state.happiness >= 4000 &&
               engine->state.population < capacity) {
        i64 growth = 1 + engine->registry.count / 4;
        engine->state.population += growth;
        if (engine->state.population > capacity) {
            engine->state.population = capacity;
        }
    }
    engine->state.tick++;
}

void ops_step(Engine *engine, const Pairs *pairs, Out *out) {
    i64 steps = 0;
    const char *text = pairs_get(pairs, "n");
    if (text == NULL || !lex_int(text, &steps) || steps < 1 || steps > 20) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    jrn_capture(&engine->journal, "STEP", &engine->state, &engine->registry);
    for (i64 index = 0; index < steps; index++) {
        tick_once(engine);
    }
    char prefix[32];
    snprintf(prefix, sizeof(prefix), "STEP n=%" PRId64, steps);
    state_line(engine, out, prefix);
}

void ops_undo(Engine *engine, const Pairs *pairs, Out *out) {
    i64 steps = 0;
    const char *text = pairs_get(pairs, "n");
    if (text == NULL || !lex_int(text, &steps) || steps < 1 || steps > 20) {
        out_add(out, "ERR BAD_VALUE\n");
        return;
    }
    Snapshot snapshot;
    if (!jrn_undo(&engine->journal, steps, &snapshot)) {
        out_add(out, "ERR UNDO_EMPTY\n");
        return;
    }
    engine->state = snapshot.state;
    reg_restore(&engine->registry, snapshot.buildings, snapshot.count);
    char prefix[32];
    snprintf(prefix, sizeof(prefix), "UNDO n=%" PRId64, steps);
    state_line(engine, out, prefix);
}
