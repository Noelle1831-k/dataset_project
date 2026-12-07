#include "common.h"

static OpResult ops_fail(StatusCode code) {
    OpResult result;
    result.code = code;
    result.text[0] = '\0';
    return result;
}

const char *ops_error(StatusCode code) {
    switch (code) {
    case ST_OK: return "";
    case ST_STATE: return "ERR STATE";
    case ST_CONFLICT: return "ERR CONFLICT";
    case ST_LIMIT: return "ERR LIMIT";
    case ST_RESOURCE: return "ERR RESOURCE";
    case ST_EMPTY: return "ERR EMPTY";
    case ST_UNKNOWN: return "ERR UNKNOWN";
    case ST_NOT_FOUND: return "ERR NOT_FOUND";
    default: return "ERR ARG";
    }
}

void ops_mark(Registry *reg, Journal *journal) {
    Snapshot snap;
    reg_snapshot(reg, &snap);
    jrn_record(journal, &snap);
}

OpResult ops_init(Registry *reg, Journal *journal, const ParsedLine *line) {
    int64_t gold = 0;
    int64_t food = 0;
    int64_t army = 0;
    OpResult result;
    if (!lex_uint(line, "gold", 0, EMP_MAX_RESOURCE, &gold) ||
        !lex_uint(line, "food", 0, EMP_MAX_RESOURCE, &food) ||
        !lex_uint(line, "army", 0, EMP_MAX_ARMY, &army)) {
        return ops_fail(ST_BAD_ARG);
    }
    reg_reset(reg, gold, food, army);
    jrn_clear(journal);
    result.code = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK INIT turn=0 gold=%" PRId64
             " food=%" PRId64 " army=%" PRId64, gold, food, army);
    return result;
}

OpResult ops_build(Registry *reg, Journal *journal, const ParsedLine *line) {
    const char *build_id = lex_value(line, "id");
    const char *kind = lex_value(line, "type");
    Building *existing = NULL;
    BuildSpec spec;
    int64_t factor = 0;
    int64_t gold_cost = 0;
    int64_t food_cost = 0;
    OpResult result;
    if (!reg->active) return ops_fail(ST_STATE);
    if (!dom_valid_id(build_id) || !dom_valid_type(kind)) return ops_fail(ST_BAD_ARG);
    existing = reg_lookup(reg, build_id);
    if (existing != NULL && strcmp(existing->type, kind) != 0) return ops_fail(ST_CONFLICT);
    if (existing != NULL && existing->level >= EMP_MAX_LEVEL) return ops_fail(ST_LIMIT);
    if (existing == NULL && reg_count(reg) >= EMP_MAX_BUILDINGS) return ops_fail(ST_LIMIT);
    spec = dom_spec(kind);
    factor = existing == NULL ? 1 : (int64_t)existing->level;
    gold_cost = spec.gold * factor;
    food_cost = spec.food * factor;
    if (reg->gold < gold_cost || reg->food < food_cost) return ops_fail(ST_RESOURCE);
    ops_mark(reg, journal);
    reg->gold -= gold_cost;
    reg->food -= food_cost;
    if (existing == NULL) existing = reg_add(reg, build_id, kind);
    else existing->level++;
    result.code = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK BUILD id=%s type=%s level=%d turn=%" PRId64
             " gold=%" PRId64 " food=%" PRId64, build_id, kind, existing->level,
             reg->turn, reg->gold, reg->food);
    return result;
}

OpResult ops_recruit(Registry *reg, Journal *journal, const ParsedLine *line) {
    int64_t count = 0;
    int64_t bonus = 0;
    int64_t added = 0;
    int64_t gold_cost = 0;
    OpResult result;
    if (!reg->active) return ops_fail(ST_STATE);
    if (!lex_uint(line, "n", 1, 2000, &count)) return ops_fail(ST_BAD_ARG);
    bonus = (int64_t)reg_barracks_count(reg) * count / 10;
    added = count + bonus;
    gold_cost = count * 2;
    if (reg->gold < gold_cost || reg->food < count) return ops_fail(ST_RESOURCE);
    if (reg->army + added > EMP_MAX_ARMY) return ops_fail(ST_LIMIT);
    ops_mark(reg, journal);
    reg->gold -= gold_cost;
    reg->food -= count;
    reg->army += added;
    result.code = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK RECRUIT requested=%" PRId64
             " added=%" PRId64 " army=%" PRId64 " gold=%" PRId64 " food=%" PRId64,
             count, added, reg->army, reg->gold, reg->food);
    return result;
}

OpResult ops_raid(Registry *reg, Journal *journal, const ParsedLine *line) {
    const char *target = lex_value(line, "target");
    int64_t units = 0;
    int64_t unit_limit = 0;
    int64_t defense = 0;
    int64_t power = 0;
    int64_t casualties = 0;
    int64_t loot_gold = 0;
    int64_t loot_food = 0;
    OpResult result;
    if (!reg->active) return ops_fail(ST_STATE);
    if (!dom_valid_id(target) || strlen(target) > 12) return ops_fail(ST_BAD_ARG);
    unit_limit = reg->army < 100000 ? reg->army : 100000;
    if (!lex_uint(line, "units", 1, unit_limit, &units)) return ops_fail(ST_BAD_ARG);
    defense = dom_raid_defense(target);
    power = units * 3 + (int64_t)reg_barracks_count(reg) * 15;
    ops_mark(reg, journal);
    reg->raids++;
    result.code = ST_OK;
    if (power > defense) {
        casualties = defense / 5;
        if (casualties > units) casualties = units;
        loot_gold = 50 + defense;
        loot_food = 30 + defense / 2;
        reg->army -= casualties;
        reg->gold += loot_gold;
        if (reg->gold > EMP_MAX_RESOURCE) reg->gold = EMP_MAX_RESOURCE;
        reg->food += loot_food;
        if (reg->food > EMP_MAX_RESOURCE) reg->food = EMP_MAX_RESOURCE;
        reg->wins++;
        snprintf(result.text, sizeof(result.text), "OK RAID target=%s result=WIN power=%" PRId64
                 " defense=%" PRId64 " casualties=%" PRId64 " loot_gold=%" PRId64
                 " loot_food=%" PRId64 " gold=%" PRId64 " food=%" PRId64 " army=%" PRId64,
                 target, power, defense, casualties, loot_gold, loot_food,
                 reg->gold, reg->food, reg->army);
        return result;
    }
    casualties = units / 2 + units % 2;
    reg->army -= casualties;
    reg->losses++;
    snprintf(result.text, sizeof(result.text), "OK RAID target=%s result=LOSS power=%" PRId64
             " defense=%" PRId64 " casualties=%" PRId64 " loot_gold=0 loot_food=0"
             " gold=%" PRId64 " food=%" PRId64 " army=%" PRId64,
             target, power, defense, casualties, reg->gold, reg->food, reg->army);
    return result;
}

OpResult ops_step(Registry *reg, Journal *journal, const ParsedLine *line) {
    int64_t turns = 0;
    int64_t food_yield = 0;
    int64_t gold_yield = 0;
    int64_t total_food = 0;
    int64_t total_gold = 0;
    int64_t total_upkeep = 0;
    int64_t tick = 0;
    int64_t upkeep = 0;
    int64_t loss = 0;
    int alerts = 0;
    int index = 0;
    OpResult result;
    if (!reg->active) return ops_fail(ST_STATE);
    if (!lex_uint(line, "turns", 1, EMP_MAX_TURNS, &turns)) return ops_fail(ST_BAD_ARG);
    ops_mark(reg, journal);
    for (index = 0; index < reg->nbuild; index++) {
        BuildSpec spec = dom_spec(reg->buildings[index].type);
        food_yield += spec.food_yield * (int64_t)reg->buildings[index].level;
        gold_yield += spec.gold_yield * (int64_t)reg->buildings[index].level;
    }
    for (tick = 0; tick < turns; tick++) {
        reg->turn++;
        reg->food += food_yield;
        if (reg->food > EMP_MAX_RESOURCE) reg->food = EMP_MAX_RESOURCE;
        reg->gold += gold_yield;
        if (reg->gold > EMP_MAX_RESOURCE) reg->gold = EMP_MAX_RESOURCE;
        total_food += food_yield;
        total_gold += gold_yield;
        upkeep = reg->army / 20;
        total_upkeep += upkeep;
        if (reg->food >= upkeep) {
            reg->food -= upkeep;
        } else {
            reg->food = 0;
            loss = reg->army > 0 ? reg->army / 10 : 0;
            if (loss < 1 && reg->army > 0) loss = 1;
            reg->army -= loss;
            if (reg->army < 0) reg->army = 0;
            reg->alerts++;
            alerts++;
        }
    }
    result.code = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK STEP turns=%" PRId64 " turn=%" PRId64
             " gold=%" PRId64 " food=%" PRId64 " army=%" PRId64 " gold_gain=%" PRId64
             " food_gain=%" PRId64 " upkeep=%" PRId64 " alerts=%d",
             turns, reg->turn, reg->gold, reg->food, reg->army,
             total_gold, total_food, total_upkeep, alerts);
    return result;
}

OpResult ops_rollback(Registry *reg, Journal *journal, const ParsedLine *line) {
    int64_t steps = 0;
    Snapshot snap;
    OpResult result;
    if (!reg->active) return ops_fail(ST_STATE);
    if (!lex_uint(line, "n", 1, 32, &steps)) return ops_fail(ST_BAD_ARG);
    if (!jrn_take(journal, (int)steps, &snap)) return ops_fail(ST_EMPTY);
    reg_load(reg, &snap);
    result.code = ST_OK;
    snprintf(result.text, sizeof(result.text), "OK ROLLBACK n=%" PRId64 " turn=%" PRId64
             " gold=%" PRId64 " food=%" PRId64 " army=%" PRId64,
             steps, reg->turn, reg->gold, reg->food, reg->army);
    return result;
}
