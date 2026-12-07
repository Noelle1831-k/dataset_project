#include "common.h"

static bool extra_keys(const ParsedLine *line, const char *const *allowed, int count) {
    for (int i = 0; i < line->npairs; i++) {
        bool found = false;
        for (int j = 0; j < count; j++) if (strcmp(line->keys[i], allowed[j]) == 0) found = true;
        if (!found) return true;
    }
    return false;
}

static bool missing_keys(const ParsedLine *line, const char *const *required, int count) {
    for (int i = 0; i < count; i++) if (!lex_has(line, required[i])) return true;
    return false;
}

static StatusCode opt_num(const ParsedLine *line, const char *key, int64_t low,
        int64_t high, int64_t fallback, int64_t *out) {
    const char *raw = lex_value(line, key);
    if (raw == NULL) { *out = fallback; return ST_OK; }
    int64_t value = 0;
    if (!lex_decode_int(raw, &value)) return ST_BAD_ARG;
    if (value < low || value > high) return ST_RANGE;
    *out = value;
    return ST_OK;
}

static StatusCode req_num(const ParsedLine *line, const char *key, int64_t low,
        int64_t high, int64_t *out) {
    if (!lex_has(line, key)) return ST_BAD_ARG;
    return opt_num(line, key, low, high, 0, out);
}

static void commit(Engine *engine) { jrn_push(&engine->journal, &engine->reg, engine->round); }

void ops_engine_init(Engine *engine) {
    memset(engine, 0, sizeof(*engine));
    reg_init(&engine->reg);
    jrn_init(&engine->journal);
    engine->round = 1;
    strcpy(engine->name, "frontier");
    commit(engine);
}

StatusCode ops_init(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"name"};
    if (extra_keys(line, allowed, 1)) return ST_BAD_ARG;
    const char *name = lex_value(line, "name");
    if (name == NULL) name = "frontier";
    if (!lex_valid_faction(name)) return ST_BAD_ARG;
    strcpy(engine->name, name);
    engine->round = 1;
    reg_clear(&engine->reg);
    jrn_init(&engine->journal);
    commit(engine);
    snprintf(out, cap, "OK INIT name=%s round=1 count=0", engine->name);
    return ST_OK;
}

StatusCode ops_register(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
    static const char *const required[] = {"id", "faction", "terrain", "troops", "supply"};
    static const char *const allowed[] = {"id", "faction", "terrain", "troops", "supply", "intel"};
    if (extra_keys(line, allowed, 6) || missing_keys(line, required, 5)) return ST_BAD_ARG;
    const char *id = lex_value(line, "id"), *faction = lex_value(line, "faction");
    if (!lex_valid_id(id) || !lex_valid_faction(faction)) return ST_BAD_ARG;
    Terrain terrain;
    if (!dom_terrain_parse(lex_value(line, "terrain"), &terrain)) return ST_BAD_ARG;
    Territory item;
    memset(&item, 0, sizeof(item));
    strcpy(item.id, id);
    strcpy(item.faction, faction);
    item.terrain = terrain;
    StatusCode status = req_num(line, "troops", 0, DOM_MAX_TROOPS, &item.troops);
    if (status != ST_OK) return status;
    status = req_num(line, "supply", 0, DOM_MAX_SUPPLY, &item.supply);
    if (status != ST_OK) return status;
    status = opt_num(line, "intel", 0, DOM_MAX_INTEL, 0, &item.intel);
    if (status != ST_OK) return status;
    if (reg_get(&engine->reg, id) != NULL) return ST_DUPLICATE;
    if (!reg_add(&engine->reg, &item)) return ST_FULL;
    commit(engine);
    snprintf(out, cap, "OK REGISTER id=%s count=%d", id, reg_count(&engine->reg));
    return ST_OK;
}

StatusCode ops_update(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"id", "troops", "supply", "intel", "terrain"};
    if (extra_keys(line, allowed, 5) || !lex_has(line, "id")) return ST_BAD_ARG;
    Territory *item = reg_get(&engine->reg, lex_value(line, "id"));
    if (item == NULL) return ST_NOT_FOUND;
    if (line->npairs == 1) return ST_BAD_ARG;
    int64_t troops = item->troops, supply = item->supply, intel = item->intel;
    Terrain terrain = item->terrain;
    StatusCode status = ST_OK;
    if (lex_has(line, "troops")) status = opt_num(line, "troops", 0, DOM_MAX_TROOPS, troops, &troops);
    if (status == ST_OK && lex_has(line, "supply")) status = opt_num(line, "supply", 0, DOM_MAX_SUPPLY, supply, &supply);
    if (status == ST_OK && lex_has(line, "intel")) status = opt_num(line, "intel", 0, DOM_MAX_INTEL, intel, &intel);
    if (status == ST_OK && lex_has(line, "terrain") && !dom_terrain_parse(lex_value(line, "terrain"), &terrain)) status = ST_BAD_ARG;
    if (status != ST_OK) return status;
    item->troops = troops; item->supply = supply; item->intel = intel; item->terrain = terrain;
    commit(engine);
    snprintf(out, cap, "OK UPDATE id=%s score=%" PRId64 " status=%s", item->id,
        dom_score(item), dom_status_name(dom_status(item)));
    return ST_OK;
}

StatusCode ops_advance(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"id", "op", "amount"};
    static const char *const required[] = {"id", "op"};
    if (extra_keys(line, allowed, 3) || missing_keys(line, required, 2)) return ST_BAD_ARG;
    Territory *item = reg_get(&engine->reg, lex_value(line, "id"));
    if (item == NULL) return ST_NOT_FOUND;
    const char *op = lex_value(line, "op");
    int64_t amount = 0;
    StatusCode status = opt_num(line, "amount", 10, 500, 100, &amount);
    if (status != ST_OK) return status;
    if (strcmp(op, "assault") == 0) {
        if (item->troops < amount) return ST_STATE;
        item->troops -= amount;
        item->supply = item->supply + amount * 2 > DOM_MAX_SUPPLY ? DOM_MAX_SUPPLY : item->supply + amount * 2;
    } else if (strcmp(op, "recon") == 0) {
        int64_t cost = amount / 2;
        if (item->supply < cost) return ST_STATE;
        item->supply -= cost;
        item->intel = item->intel + amount / 3 > DOM_MAX_INTEL ? DOM_MAX_INTEL : item->intel + amount / 3;
    } else if (strcmp(op, "fortify") == 0) {
        int64_t cost = amount * 2;
        if (item->supply < cost) return ST_STATE;
        item->supply -= cost;
        item->troops = item->troops + amount * 3 > DOM_MAX_TROOPS ? DOM_MAX_TROOPS : item->troops + amount * 3;
    } else return ST_BAD_ARG;
    engine->round++;
    commit(engine);
    snprintf(out, cap, "OK ADVANCE id=%s op=%s amount=%" PRId64 " round=%" PRId64 " score=%" PRId64 " status=%s",
        item->id, op, amount, engine->round, dom_score(item), dom_status_name(dom_status(item)));
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"id"};
    if (extra_keys(line, allowed, 1) || !lex_has(line, "id")) return ST_BAD_ARG;
    const char *id = lex_value(line, "id");
    if (!reg_remove(&engine->reg, id)) return ST_NOT_FOUND;
    commit(engine);
    snprintf(out, cap, "OK REMOVE id=%s count=%d", id, reg_count(&engine->reg));
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const ParsedLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"steps"};
    if (extra_keys(line, allowed, 1)) return ST_BAD_ARG;
    int64_t steps = 1;
    StatusCode status = opt_num(line, "steps", 1, 64, 1, &steps);
    if (status != ST_OK) return status;
    if (!jrn_rollback(&engine->journal, (int)steps, &engine->round, &engine->reg)) return ST_EMPTY;
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " round=%" PRId64 " count=%d",
        steps, engine->round, reg_count(&engine->reg));
    return ST_OK;
}
