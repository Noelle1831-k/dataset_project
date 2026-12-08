#include "common.h"

static StatusCode fail(Engine *engine, StatusCode status, const char *detail) {
    snprintf(engine->detail, sizeof(engine->detail), "%s", detail == NULL ? "" : detail);
    return status;
}

static bool require_args(Engine *engine, const Args *args, const char *const *required,
                        int required_count, const char *const *optional,
                        int optional_count) {
    (void)engine;
    return lex_require(args, required, required_count, optional, optional_count) == ST_OK
        ? true : false;
}

static Character *lookup(Engine *engine, const char *id) {
    return reg_get(engine->registry, id);
}

StatusCode ops_create(Engine *engine, const Args *args, Output *out) {
    static const char *const required[] = {"id", "name", "race", "class"};
    engine->detail[0] = '\0';
    if (!require_args(engine, args, required, 4, NULL, 0)) return fail(engine, ST_BAD_ARG, "");
    char id[32];
    char name[32];
    int race = -1;
    int klass = -1;
    if (lex_identifier(args, "id", ID_MAX, id, sizeof(id)) != ST_OK ||
        lex_identifier(args, "name", CHARACTER_NAME_MAX, name, sizeof(name)) != ST_OK ||
        lex_enum(args, "race", RACE_NAMES, 4, &race) != ST_OK ||
        lex_enum(args, "class", CLASS_NAMES, 4, &klass) != ST_OK) {
        return fail(engine, ST_BAD_ARG, "");
    }
    Character character = dom_build(id, name, race, klass);
    if (!reg_add(engine->registry, &character)) {
        char detail[64];
        snprintf(detail, sizeof(detail), "id=%s", id);
        return fail(engine, ST_EXISTS, detail);
    }
    if (jrn_record(engine->journal, "CREATE") < 0) return fail(engine, ST_INTERNAL, "");
    met_add(out, "OK CREATE id=%s level=1 xp=0 points=3 score=%" PRId64, id,
            dom_score(&character));
    return ST_OK;
}

StatusCode ops_train(Engine *engine, const Args *args, Output *out) {
    static const char *const required[] = {"id"};
    static const char *const optional[] = {"xp", "stat", "points"};
    engine->detail[0] = '\0';
    if (!require_args(engine, args, required, 1, optional, 3)) {
        return fail(engine, ST_BAD_ARG, "");
    }
    char id[32];
    if (lex_identifier(args, "id", ID_MAX, id, sizeof(id)) != ST_OK) {
        return fail(engine, ST_BAD_ARG, "");
    }
    Character *character = lookup(engine, id);
    if (character == NULL) {
        char detail[64];
        snprintf(detail, sizeof(detail), "id=%s", id);
        return fail(engine, ST_NOT_FOUND, detail);
    }
    bool has_xp = lex_has(args, "xp");
    bool has_stat = lex_has(args, "stat");
    bool has_points = lex_has(args, "points");
    if (has_xp && !has_stat && !has_points) {
        int64_t gain = 0;
        if (lex_int(args, "xp", 1, 5000, &gain) != ST_OK) return fail(engine, ST_BAD_ARG, "");
        dom_apply_experience(character, gain);
        if (jrn_record(engine->journal, "TRAIN_XP") < 0) return fail(engine, ST_INTERNAL, "");
        met_add(out, "OK TRAIN id=%s xp_gain=%" PRId64 " level=%" PRId64 " xp=%" PRId64
                " points=%" PRId64, id, gain, character->level, character->xp,
                character->points);
        return ST_OK;
    }
    if (has_stat && has_points && !has_xp) {
        int stat = -1;
        int64_t amount = 0;
        if (lex_enum(args, "stat", STAT_NAMES, 4, &stat) != ST_OK ||
            lex_int(args, "points", 1, 999, &amount) != ST_OK) {
            return fail(engine, ST_BAD_ARG, "");
        }
        if (amount > character->points) {
            char detail[64];
            snprintf(detail, sizeof(detail), "points=%" PRId64, character->points);
            return fail(engine, ST_POLICY, detail);
        }
        character->points -= amount;
        character->stats[stat] += amount;
        if (jrn_record(engine->journal, "TRAIN_STAT") < 0) return fail(engine, ST_INTERNAL, "");
        met_add(out, "OK TRAIN id=%s stat=%s gain=%" PRId64 " level=%" PRId64
                " xp=%" PRId64 " points=%" PRId64, id, STAT_NAMES[stat], amount,
                character->level, character->xp, character->points);
        return ST_OK;
    }
    return fail(engine, ST_BAD_ARG, "");
}

StatusCode ops_equip(Engine *engine, const Args *args, Output *out) {
    static const char *const required[] = {"id", "slot", "item"};
    engine->detail[0] = '\0';
    if (!require_args(engine, args, required, 3, NULL, 0)) return fail(engine, ST_BAD_ARG, "");
    char id[32];
    int slot = -1;
    if (lex_identifier(args, "id", ID_MAX, id, sizeof(id)) != ST_OK ||
        lex_enum(args, "slot", SLOT_NAMES, 3, &slot) != ST_OK) {
        return fail(engine, ST_BAD_ARG, "");
    }
    Character *character = lookup(engine, id);
    if (character == NULL) {
        char detail[64];
        snprintf(detail, sizeof(detail), "id=%s", id);
        return fail(engine, ST_NOT_FOUND, detail);
    }
    const char *text = lex_get(args, "item");
    char item[ARG_VALUE];
    snprintf(item, sizeof(item), "%s", text == NULL ? "" : text);
    for (size_t index = 0; item[index] != '\0'; ++index) {
        item[index] = (char)toupper((unsigned char)item[index]);
    }
    int selected = -1;
    bool none = strcmp(item, "NONE") == 0;
    if (!none) {
        selected = dom_item_find(item);
        if (selected < 0 || dom_item_slot(selected) != slot) {
            return fail(engine, ST_BAD_ARG, "");
        }
    }
    int old = character->equipment[slot];
    if (old >= 0) character->stats[dom_item_stat(old)] -= dom_item_bonus(old);
    if (!none) character->stats[dom_item_stat(selected)] += dom_item_bonus(selected);
    character->equipment[slot] = none ? -1 : selected;
    if (jrn_record(engine->journal, "EQUIP") < 0) return fail(engine, ST_INTERNAL, "");
    met_add(out, "OK EQUIP id=%s slot=%s item=%s bonus=%" PRId64, id, SLOT_NAMES[slot],
            item, none ? 0 : dom_item_bonus(selected));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Args *args, Output *out) {
    static const char *const required[] = {"id"};
    engine->detail[0] = '\0';
    if (!require_args(engine, args, required, 1, NULL, 0)) return fail(engine, ST_BAD_ARG, "");
    char id[32];
    if (lex_identifier(args, "id", ID_MAX, id, sizeof(id)) != ST_OK) {
        return fail(engine, ST_BAD_ARG, "");
    }
    if (!reg_remove(engine->registry, id)) {
        char detail[64];
        snprintf(detail, sizeof(detail), "id=%s", id);
        return fail(engine, ST_NOT_FOUND, detail);
    }
    if (jrn_record(engine->journal, "REMOVE") < 0) return fail(engine, ST_INTERNAL, "");
    met_add(out, "OK REMOVE id=%s", id);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Args *args, Output *out) {
    static const char *const required[] = {"n"};
    engine->detail[0] = '\0';
    if (!require_args(engine, args, required, 1, NULL, 0)) return fail(engine, ST_BAD_ARG, "");
    int64_t steps = 0;
    if (lex_int(args, "n", 1, 10000, &steps) != ST_OK) return fail(engine, ST_BAD_ARG, "");
    int available = jrn_available(engine->journal);
    if (available == 0) return fail(engine, ST_EMPTY, "history=0");
    int remaining = 0;
    if (jrn_rollback(engine->journal, steps, &remaining) != ST_OK) {
        char detail[64];
        snprintf(detail, sizeof(detail), "history=%d", available);
        return fail(engine, ST_BAD_ARG, detail);
    }
    met_add(out, "OK ROLLBACK n=%" PRId64 " remaining=%d", steps, remaining);
    return ST_OK;
}

StatusCode ops_inspect(Engine *engine, const Args *args, Output *out) {
    static const char *const required[] = {"id"};
    engine->detail[0] = '\0';
    if (!require_args(engine, args, required, 1, NULL, 0)) return fail(engine, ST_BAD_ARG, "");
    char id[32];
    if (lex_identifier(args, "id", ID_MAX, id, sizeof(id)) != ST_OK) {
        return fail(engine, ST_BAD_ARG, "");
    }
    Character *character = lookup(engine, id);
    if (character == NULL) {
        char detail[64];
        snprintf(detail, sizeof(detail), "id=%s", id);
        return fail(engine, ST_NOT_FOUND, detail);
    }
    char line[OUT_LINE];
    size_t used = 0;
    used += (size_t)snprintf(line + used, sizeof(line) - used,
        "CHAR id=%s name=%s race=%s class=%s level=%" PRId64 " xp=%" PRId64
        " points=%" PRId64, id, character->name, RACE_NAMES[character->race],
        CLASS_NAMES[character->klass], character->level, character->xp,
        character->points);
    for (int index = 0; index < 4; ++index) {
        used += (size_t)snprintf(line + used, sizeof(line) - used, " %s=%" PRId64,
                                 STAT_NAMES[index], character->stats[index]);
    }
    for (int slot = 0; slot < 3; ++slot) {
        used += (size_t)snprintf(line + used, sizeof(line) - used, " %s=%s",
                                 SLOT_NAMES[slot], dom_item_name(character->equipment[slot]));
    }
    snprintf(line + used, sizeof(line) - used, " score=%" PRId64, dom_score(character));
    met_add(out, "%s", line);
    return ST_OK;
}
