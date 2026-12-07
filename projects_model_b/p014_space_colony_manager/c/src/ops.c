#include "common.h"

static const char *NAME_ARGS[] = {"name", "planet"};
static const char *BUILD_ARGS[] = {"kind"};
static const char *UPGRADE_ARGS[] = {"id"};
static const char *STEP_ARGS[] = {"ticks"};
static const char *ROLLBACK_ARGS[] = {"steps"};

static bool check_allowed(const LexResult *args, const char *const *allowed,
                          int allowed_count, Error *err) {
    for (int index = 0; index < args->argc; index++) {
        bool found = false;
        for (int check = 0; check < allowed_count; check++) {
            if (strcmp(args->keys[index], allowed[check]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            char detail[32];
            snprintf(detail, sizeof(detail), "key=%s", args->keys[index]);
            err_set(err, "ARG", detail);
            return false;
        }
    }
    return true;
}

static bool require_ready(const OperationEngine *engine, Error *err) {
    if (!engine->ready) {
        err_set(err, "STATE", "init_required");
        return false;
    }
    return true;
}

static void lower_copy(char *out, size_t size, const char *value) {
    snprintf(out, size, "%s", value);
    lex_lower(out);
}

static void ops_save(OperationEngine *engine) {
    Snapshot snap;
    snap.state = engine->state;
    snap.structure_count = engine->registry.count;
    memcpy(snap.structures, engine->registry.items,
           sizeof(Structure) * (size_t)engine->registry.count);
    jrn_push(&engine->journal, &snap);
}

static void ops_load(OperationEngine *engine, const Snapshot *snap) {
    engine->state = snap->state;
    reg_restore(&engine->registry, snap->structures, snap->structure_count);
}

void ops_init_engine(OperationEngine *engine) {
    memset(engine, 0, sizeof(*engine));
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

bool ops_init_colony(OperationEngine *engine, const LexResult *args,
                     LineBuffer *out, Error *err) {
    if (!check_allowed(args, NAME_ARGS, 2, err)) {
        return false;
    }
    const char *name = lex_value(args, "name");
    const char *planet_value = lex_value(args, "planet");
    if (name == NULL || planet_value == NULL) {
        err_set(err, "ARG", "missing=name_planet");
        return false;
    }
    if (!dom_valid_name(name)) {
        err_set(err, "ARG", "key=name");
        return false;
    }
    char planet[PLANET_TEXT];
    lower_copy(planet, sizeof(planet), planet_value);
    if (dom_planet(planet) == NULL) {
        err_set(err, "ARG", "key=planet");
        return false;
    }
    dom_state_init(&engine->state, name, planet);
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    engine->ready = true;
    lines_add(out, "OK INIT name=%s planet=%s turn=0", name, planet);
    return true;
}

bool ops_build(OperationEngine *engine, const LexResult *args,
               LineBuffer *out, Error *err) {
    if (!check_allowed(args, BUILD_ARGS, 1, err)) {
        return false;
    }
    if (!require_ready(engine, err)) {
        return false;
    }
    const char *kind_value = lex_value(args, "kind");
    if (kind_value == NULL) {
        err_set(err, "ARG", "missing=kind");
        return false;
    }
    char kind[KIND_TEXT];
    lower_copy(kind, sizeof(kind), kind_value);
    const BuildSpec *spec = dom_build(kind);
    if (spec == NULL) {
        err_set(err, "ARG", "key=kind");
        return false;
    }
    const i64 count = (i64)reg_count_kind(&engine->registry, kind);
    const i64 credits = spec->credits * (count + 1);
    const i64 alloy = spec->alloy * (count + 1);
    if (engine->state.credits < credits) {
        err_set(err, "RESOURCE", "credits");
        return false;
    }
    if (engine->state.alloy < alloy) {
        err_set(err, "RESOURCE", "alloy");
        return false;
    }
    if (engine->registry.count >= MAX_STRUCTURES) {
        err_set(err, "LIMIT", "structures");
        return false;
    }
    ops_save(engine);
    Structure *item = reg_add(&engine->registry, kind, 1);
    engine->state.credits -= credits;
    engine->state.alloy -= alloy;
    engine->state.built++;
    char label[16];
    char detail[24];
    dom_label(item, label, sizeof(label));
    snprintf(detail, sizeof(detail), "id=%s", label);
    jrn_record(&engine->journal, engine->state.turn, "BUILD", detail);
    lines_add(out, "OK BUILD id=%s kind=%s level=1 credits=%lld alloy=%lld",
              label, kind, (long long)engine->state.credits,
              (long long)engine->state.alloy);
    return true;
}

bool ops_upgrade(OperationEngine *engine, const LexResult *args,
                 LineBuffer *out, Error *err) {
    if (!check_allowed(args, UPGRADE_ARGS, 1, err)) {
        return false;
    }
    if (!require_ready(engine, err)) {
        return false;
    }
    const char *id_value = lex_value(args, "id");
    if (id_value == NULL) {
        err_set(err, "ARG", "missing=id");
        return false;
    }
    Structure *item = (Structure *)reg_get(&engine->registry, id_value);
    if (item == NULL) {
        char upper[32];
        snprintf(upper, sizeof(upper), "%s", id_value);
        lex_upper(upper);
        char detail[48];
        snprintf(detail, sizeof(detail), "id=%s", upper);
        err_set(err, "NOT_FOUND", detail);
        return false;
    }
    if (item->level >= 5) {
        err_set(err, "LIMIT", "level");
        return false;
    }
    const i64 credits = 90 + (i64)item->level * 70;
    const i64 alloy = 20 + (i64)item->level * 15;
    if (engine->state.credits < credits) {
        err_set(err, "RESOURCE", "credits");
        return false;
    }
    if (engine->state.alloy < alloy) {
        err_set(err, "RESOURCE", "alloy");
        return false;
    }
    ops_save(engine);
    item->level++;
    engine->state.credits -= credits;
    engine->state.alloy -= alloy;
    engine->state.upgraded++;
    char label[16];
    dom_label(item, label, sizeof(label));
    char detail[24];
    snprintf(detail, sizeof(detail), "id=%s", label);
    jrn_record(&engine->journal, engine->state.turn, "UPGRADE", detail);
    lines_add(out, "OK UPGRADE id=%s level=%d credits=%lld alloy=%lld",
              label, item->level, (long long)engine->state.credits,
              (long long)engine->state.alloy);
    return true;
}

static void ops_one_tick(OperationEngine *engine) {
    i64 credit_gain = 0;
    i64 alloy_gain = 0;
    i64 food_gain = 0;
    i64 research_gain = 0;
    for (int index = 0; index < engine->registry.count; index++) {
        const Structure *item = &engine->registry.items[index];
        if (strcmp(item->kind, "solar") == 0) {
            credit_gain += (i64)(item->level + 4);
        } else if (strcmp(item->kind, "extractor") == 0) {
            alloy_gain += (i64)(2 * item->level + 3);
            food_gain += 1 + (strcmp(engine->state.planet, "terra") == 0 ? 1 : 0);
            if (strcmp(engine->state.planet, "mars") == 0) {
                alloy_gain += 1;
            }
        } else if (strcmp(item->kind, "lab") == 0) {
            research_gain += (i64)(item->level + 2);
            if (strcmp(engine->state.planet, "europa") == 0) {
                research_gain += 1;
            }
        }
    }
    const i64 need = (engine->state.pop + 4) / 5;
    const i64 upkeep = (i64)engine->registry.count * 2 + engine->state.pop / 10;
    const i64 capacity = reg_capacity(&engine->registry);
    const i64 available_food = engine->state.food + food_gain;
    const bool shortage = available_food < need;
    engine->state.credits += credit_gain - upkeep;
    if (engine->state.credits < 0) {
        engine->state.credits = 0;
    }
    engine->state.alloy += alloy_gain;
    engine->state.food = available_food - need;
    if (engine->state.food < 0) {
        engine->state.food = 0;
    }
    engine->state.research += research_gain;
    if (shortage) {
        engine->state.morale -= 300;
        engine->state.shortages++;
    } else {
        engine->state.morale += 50;
    }
    const bool crowded = engine->state.pop > capacity;
    if (crowded) {
        engine->state.morale -= 250;
        engine->state.overcrowded++;
    }
    if (engine->state.morale < 0) {
        engine->state.morale = 0;
    }
    if (engine->state.morale > 10000) {
        engine->state.morale = 10000;
    }
    engine->state.turn++;
    if (shortage || crowded || engine->state.morale < 3000) {
        engine->state.alerts++;
    }
    if (shortage && engine->state.morale < 2000 && engine->state.pop > 0) {
        engine->state.pop--;
    } else if (capacity >= engine->state.pop + 1 && engine->state.food >= 20 &&
               engine->state.morale >= 5000 && engine->state.turn % 3 == 0) {
        engine->state.pop++;
    }
}

bool ops_step(OperationEngine *engine, const LexResult *args,
              LineBuffer *out, Error *err) {
    if (!check_allowed(args, STEP_ARGS, 1, err)) {
        return false;
    }
    if (!require_ready(engine, err)) {
        return false;
    }
    const char *ticks_value = lex_value(args, "ticks");
    if (ticks_value == NULL) {
        err_set(err, "ARG", "missing=ticks");
        return false;
    }
    i64 ticks = 0;
    if (!lex_parse_int(ticks_value, 1, 50, &ticks)) {
        err_set(err, "BOUNDS", "key=ticks");
        return false;
    }
    ops_save(engine);
    for (i64 index = 0; index < ticks; index++) {
        ops_one_tick(engine);
    }
    char detail[24];
    snprintf(detail, sizeof(detail), "ticks=%lld", (long long)ticks);
    jrn_record(&engine->journal, engine->state.turn, "STEP", detail);
    lines_add(out, "OK STEP ticks=%lld turn=%d credits=%lld alloy=%lld food=%lld research=%lld pop=%lld morale=%lld",
              (long long)ticks, engine->state.turn, (long long)engine->state.credits,
              (long long)engine->state.alloy, (long long)engine->state.food,
              (long long)engine->state.research, (long long)engine->state.pop,
              (long long)engine->state.morale);
    return true;
}

bool ops_rollback(OperationEngine *engine, const LexResult *args,
                  LineBuffer *out, Error *err) {
    if (!check_allowed(args, ROLLBACK_ARGS, 1, err)) {
        return false;
    }
    if (!require_ready(engine, err)) {
        return false;
    }
    i64 steps = 1;
    if (lex_has(args, "steps") &&
        !lex_parse_int(lex_value(args, "steps"), 1, 100000, &steps)) {
        err_set(err, "BOUNDS", "key=steps");
        return false;
    }
    Snapshot snap;
    if (!jrn_rewind(&engine->journal, (int)steps, &snap)) {
        err_set(err, "EMPTY", "history");
        return false;
    }
    ops_load(engine, &snap);
    engine->state.rollbacks++;
    char detail[24];
    snprintf(detail, sizeof(detail), "steps=%lld", (long long)steps);
    jrn_record(&engine->journal, engine->state.turn, "ROLLBACK", detail);
    lines_add(out, "OK ROLLBACK steps=%lld turn=%d structures=%d",
              (long long)steps, engine->state.turn, engine->registry.count);
    return true;
}
