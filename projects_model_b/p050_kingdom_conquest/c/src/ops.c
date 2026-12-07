#include "common.h"

static const char *const INIT_KEYS[] = {"gold", "food", "wood", "pop", "land"};
static const char *const DEVELOP_KEYS[] = {"kind", "n"};
static const char *const MARCH_KEYS[] = {"target", "inf", "arc", "cav"};
static const char *const STEP_KEYS[] = {"n"};

StatusCode ops_init(Engine *engine, const Args *args, LineList *out)
{
    StatusCode status = args_only(args, INIT_KEYS, 5);
    if (status != ST_OK) {
        return status;
    }
    if (reg_initialized(engine->reg)) {
        return ST_CONFLICT;
    }
    int64_t gold = 0;
    int64_t food = 0;
    int64_t wood = 0;
    int64_t pop = 0;
    int64_t land = 0;
    status = args_int_opt(args, "gold", 600, &gold);
    if (status == ST_OK) {
        status = args_int_opt(args, "food", 400, &food);
    }
    if (status == ST_OK) {
        status = args_int_opt(args, "wood", 300, &wood);
    }
    if (status == ST_OK) {
        status = args_int_opt(args, "pop", 120, &pop);
    }
    if (status == ST_OK) {
        status = args_int_opt(args, "land", 6, &land);
    }
    if (status != ST_OK) {
        return status;
    }
    const int64_t resources[3] = {gold, food, wood};
    for (int i = 0; i < 3; ++i) {
        if (resources[i] < 0 || resources[i] > RESOURCE_MAX) {
            return ST_RANGE;
        }
    }
    if (pop < 0 || pop > 100000 || land < 1 || land > 100) {
        return ST_RANGE;
    }
    jrn_record(engine->journal, "INIT", &engine->reg->state);
    reg_start(engine->reg, gold, food, wood, pop, land);
    lines_pushf(out, "OK INIT turn=1 gold=%" PRId64 " food=%" PRId64
                " wood=%" PRId64 " pop=%" PRId64 " land=%" PRId64 " cap=%" PRId64,
                gold, food, wood, pop, land, reg_capacity(engine->reg));
    return ST_OK;
}

StatusCode ops_develop(Engine *engine, const Args *args, LineList *out)
{
    StatusCode status = args_only(args, DEVELOP_KEYS, 2);
    if (status != ST_OK) {
        return status;
    }
    if (!args_has(args, "kind")) {
        return ST_BAD_ARG;
    }
    char kind[MAX_TOKEN + 1];
    status = args_word(args, "kind", kind, sizeof(kind));
    if (status != ST_OK) {
        return status;
    }
    if (!dom_is_develop_kind(kind)) {
        return ST_BAD_ARG;
    }
    int64_t count = 0;
    status = args_int_opt(args, "n", 1, &count);
    if (status != ST_OK) {
        return status;
    }
    if (count < 1 || count > 500) {
        return ST_RANGE;
    }
    State *state = &engine->reg->state;
    Cost cost;
    if (dom_build_cost(kind, &cost)) {
        if (state->gold < cost.gold * count || state->wood < cost.wood * count) {
            return ST_RESOURCE;
        }
        jrn_record(engine->journal, "DEVELOP", state);
        state->gold -= cost.gold * count;
        state->wood -= cost.wood * count;
        if (strcmp(kind, "farm") == 0) {
            state->farm += count;
        } else if (strcmp(kind, "market") == 0) {
            state->market += count;
        } else if (strcmp(kind, "lumber") == 0) {
            state->lumber += count;
        } else {
            state->barracks += count;
        }
    } else if (dom_unit_cost(kind, &cost)) {
        if (state->gold < cost.gold * count || state->food < cost.food * count) {
            return ST_RESOURCE;
        }
        if (reg_troops(engine->reg) + count > reg_capacity(engine->reg)) {
            return ST_RANGE;
        }
        jrn_record(engine->journal, "DEVELOP", state);
        state->gold -= cost.gold * count;
        state->food -= cost.food * count;
        if (strcmp(kind, "infantry") == 0) {
            state->inf += count;
        } else if (strcmp(kind, "archer") == 0) {
            state->arc += count;
        } else {
            state->cav += count;
        }
    } else {
        return ST_BAD_ARG;
    }
    reg_bump(engine->reg, "develops");
    lines_pushf(out, "OK DEVELOP kind=%s n=%" PRId64 " gold=%" PRId64
                " food=%" PRId64 " wood=%" PRId64 " troops=%" PRId64 " cap=%" PRId64,
                kind, count, state->gold, state->food, state->wood,
                reg_troops(engine->reg), reg_capacity(engine->reg));
    return ST_OK;
}

StatusCode ops_march(Engine *engine, const Args *args, LineList *out)
{
    StatusCode status = args_only(args, MARCH_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    int64_t target = 0;
    status = args_int(args, "target", &target);
    if (status != ST_OK) {
        return status;
    }
    if (target < 1 || target > 8) {
        return ST_NOT_FOUND;
    }
    if (reg_owns(engine->reg, target)) {
        return ST_CONFLICT;
    }
    int64_t inf = 0;
    int64_t arc = 0;
    int64_t cav = 0;
    status = args_int_opt(args, "inf", 0, &inf);
    if (status == ST_OK) {
        status = args_int_opt(args, "arc", 0, &arc);
    }
    if (status == ST_OK) {
        status = args_int_opt(args, "cav", 0, &cav);
    }
    if (status != ST_OK) {
        return status;
    }
    State *state = &engine->reg->state;
    if (inf < 0 || arc < 0 || cav < 0) {
        return ST_RANGE;
    }
    if (inf > state->inf || arc > state->arc || cav > state->cav) {
        return ST_RANGE;
    }
    int64_t sent = inf + arc + cav;
    if (sent == 0) {
        return ST_BAD_ARG;
    }
    const Province *row = dom_province(target);
    if (row == NULL) {
        return ST_NOT_FOUND;
    }
    int64_t power = 3 * inf + 5 * arc + 8 * cav;
    int64_t defense = row->defense;
    jrn_record(engine->journal, "MARCH", state);
    state->marches += 1;
    int64_t losses = 0;
    int64_t survivors = 0;
    int64_t loot = 0;
    const char *result = "loss";
    if (power >= defense) {
        losses = (defense * sent) / (power + defense);
        survivors = sent - losses;
        int64_t remaining = losses;
        int64_t take = inf < remaining ? inf : remaining;
        remaining -= take;
        state->inf -= take;
        take = arc < remaining ? arc : remaining;
        remaining -= take;
        state->arc -= take;
        take = cav < remaining ? cav : remaining;
        state->cav -= take;
        state->gold += row->loot;
        reg_annex(engine->reg, target, 2);
        state->wins += 1;
        loot = row->loot;
        result = "win";
    } else {
        losses = sent;
        survivors = 0;
        state->inf -= inf;
        state->arc -= arc;
        state->cav -= cav;
        state->losses += 1;
    }
    lines_pushf(out, "OK MARCH target=%" PRId64 " result=%s power=%" PRId64
                " def=%" PRId64 " losses=%" PRId64 " survivors=%" PRId64
                " loot=%" PRId64 " owned=%d",
                target, result, power, defense, losses, survivors, loot,
                state->owned_count);
    return ST_OK;
}

void ops_tick(Engine *engine)
{
    State *state = &engine->reg->state;
    state->gold += state->market * 18;
    state->food += state->farm * 30;
    state->wood += state->lumber * 25;
    state->food -= state->pop / 10 + reg_troops(engine->reg) / 2;
    state->gold -= reg_troops(engine->reg) / 4;
    if (state->food < 0) {
        state->food = 0;
        state->pop -= state->pop / 20;
    } else {
        state->pop += state->land * 3 + 1;
        if (state->pop > state->land * 40) {
            state->pop = state->land * 40;
        }
    }
    if (state->gold < 0) {
        state->gold = 0;
    }
    state->turn += 1;
}

StatusCode ops_step(Engine *engine, const Args *args, LineList *out)
{
    StatusCode status = args_only(args, STEP_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t ticks = 0;
    status = args_int_opt(args, "n", 1, &ticks);
    if (status != ST_OK) {
        return status;
    }
    if (ticks < 1 || ticks > 50) {
        return ST_RANGE;
    }
    State *state = &engine->reg->state;
    jrn_record(engine->journal, "STEP", state);
    reg_bump(engine->reg, "steps");
    for (int64_t i = 0; i < ticks; ++i) {
        ops_tick(engine);
    }
    lines_pushf(out, "OK STEP turn=%" PRId64 " gold=%" PRId64 " food=%" PRId64
                " wood=%" PRId64 " pop=%" PRId64 " troops=%" PRId64,
                state->turn, state->gold, state->food, state->wood, state->pop,
                reg_troops(engine->reg));
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, const Args *args, LineList *out)
{
    StatusCode status = args_only(args, NULL, 0);
    if (status != ST_OK) {
        return status;
    }
    char op[16];
    State snapshot;
    if (!jrn_rollback(engine->journal, op, sizeof(op), &snapshot)) {
        return ST_EMPTY;
    }
    engine->reg->state = snapshot;
    lines_pushf(out, "OK UNDO op=%s turn=%" PRId64 " gold=%" PRId64
                " food=%" PRId64 " wood=%" PRId64,
                op, snapshot.turn, snapshot.gold, snapshot.food, snapshot.wood);
    return ST_OK;
}
