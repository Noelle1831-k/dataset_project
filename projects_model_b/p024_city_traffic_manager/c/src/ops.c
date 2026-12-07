#include "common.h"

static const char *INIT_KEYS[] = {"cap", "mode"};
static const char *ADD_KEYS[] = {"id", "kind", "zone", "flow", "capacity"};
static const char *UPDATE_KEYS[] = {"id", "flow", "capacity", "zone"};
static const char *REMOVE_KEYS[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"n"};

static int ops_init(OperationEngine *engine, const Command *cmd, Output *out) {
    int64_t cap = 100;
    Mode mode = MODE_BALANCED;
    const char *text;
    if (!lex_reject(cmd, INIT_KEYS, 2)) return 0;
    if (lex_has(cmd, "cap")) {
        text = lex_require(cmd, "cap");
        if (text == NULL || !lex_uint(text, 1000, &cap)) return 0;
    }
    if (lex_has(cmd, "mode")) {
        text = lex_require(cmd, "mode");
        if (text == NULL || !dom_mode_parse(text, &mode)) return 0;
    }
    if (cap < 1) {
        err_set("ARG");
        return 0;
    }
    if (!reg_configure(&engine->registry, cap, mode)) return 0;
    jrn_clear(&engine->journal);
    out_addf(out, "OK INIT cap=%" PRId64 " mode=%s", cap, dom_mode_name(mode));
    return 1;
}

static int ops_add(OperationEngine *engine, const Command *cmd, Output *out) {
    const char *id_text = lex_require(cmd, "id");
    const char *kind_text;
    const char *zone_text;
    const char *flow_text;
    const char *capacity_text;
    char ident[MAX_ID];
    AssetKind kind;
    Zone zone;
    int64_t flow;
    int64_t capacity;
    Asset asset;
    int64_t util;
    if (!lex_reject(cmd, ADD_KEYS, 5) || id_text == NULL) return 0;
    if (!lex_id(id_text, ident)) return 0;
    if (reg_find(&engine->registry, ident) != NULL) {
        err_set("DUPLICATE");
        return 0;
    }
    if (reg_count(&engine->registry) >= engine->registry.capacity) {
        err_set("CAPACITY");
        return 0;
    }
    kind_text = lex_require(cmd, "kind");
    zone_text = lex_require(cmd, "zone");
    flow_text = lex_require(cmd, "flow");
    capacity_text = lex_require(cmd, "capacity");
    if (kind_text == NULL || zone_text == NULL || flow_text == NULL ||
        capacity_text == NULL) return 0;
    if (!dom_kind_parse(kind_text, &kind) || !dom_zone_parse(zone_text, &zone)) {
        return 0;
    }
    if (!lex_uint(flow_text, 1000000, &flow) ||
        !lex_uint(capacity_text, 1000000, &capacity)) return 0;
    if (!dom_build(&asset, ident, kind, zone, flow, capacity)) return 0;
    reg_insert(&engine->registry, &asset);
    reg_bump(&engine->registry);
    jrn_record_add(&engine->journal, ident);
    util = dom_util(&asset);
    out_addf(out, "OK ADD id=%s util=%" PRId64 " level=%s", ident, util,
             dom_level_name(dom_level(util)));
    return 1;
}

static int ops_update(OperationEngine *engine, const Command *cmd, Output *out) {
    const char *id_text = lex_require(cmd, "id");
    Asset *asset;
    Asset prior;
    bool has_flow;
    bool has_capacity;
    bool has_zone;
    int64_t flow = 0;
    int64_t capacity = 0;
    Zone zone = ZONE_NORTH;
    int64_t util;
    if (!lex_reject(cmd, UPDATE_KEYS, 4) || id_text == NULL) return 0;
    {
        char ident[MAX_ID];
        if (!lex_id(id_text, ident)) return 0;
        asset = reg_find(&engine->registry, ident);
    }
    if (asset == NULL) {
        err_set("NOT_FOUND");
        return 0;
    }
    has_flow = lex_has(cmd, "flow");
    has_capacity = lex_has(cmd, "capacity");
    has_zone = lex_has(cmd, "zone");
    if (!has_flow && !has_capacity && !has_zone) {
        err_set("ARG");
        return 0;
    }
    if (has_flow && !lex_uint(lex_require(cmd, "flow"), 1000000, &flow)) return 0;
    if (has_capacity &&
        !lex_uint(lex_require(cmd, "capacity"), 1000000, &capacity)) return 0;
    if (has_zone && !dom_zone_parse(lex_require(cmd, "zone"), &zone)) return 0;
    prior = *asset;
    if (!dom_revise(asset, has_flow, flow, has_capacity, capacity, has_zone, zone)) {
        return 0;
    }
    jrn_record_update(&engine->journal, &prior);
    reg_bump(&engine->registry);
    util = dom_util(asset);
    out_addf(out, "OK UPDATE id=%s util=%" PRId64 " level=%s", asset->ident, util,
             dom_level_name(dom_level(util)));
    return 1;
}

static int ops_remove(OperationEngine *engine, const Command *cmd, Output *out) {
    const char *id_text = lex_require(cmd, "id");
    char ident[MAX_ID];
    Asset prior;
    if (!lex_reject(cmd, REMOVE_KEYS, 1) || id_text == NULL) return 0;
    if (!lex_id(id_text, ident)) return 0;
    if (!reg_remove(&engine->registry, ident, &prior)) {
        err_set("NOT_FOUND");
        return 0;
    }
    reg_bump(&engine->registry);
    jrn_record_remove(&engine->journal, &prior);
    out_addf(out, "OK REMOVE id=%s", ident);
    return 1;
}

static void ops_replay(OperationEngine *engine, const JournalEntry *entry) {
    Asset *current;
    if (entry->op == JRN_ADD) {
        reg_remove(&engine->registry, entry->ident, NULL);
    } else if (entry->op == JRN_UPDATE) {
        current = reg_find(&engine->registry, entry->ident);
        if (current != NULL) *current = entry->asset;
    } else if (entry->op == JRN_REMOVE) {
        reg_insert(&engine->registry, &entry->asset);
    }
}

static int ops_rollback(OperationEngine *engine, const Command *cmd, Output *out) {
    int64_t count = 1;
    JournalEntry taken[MAX_JOURNAL];
    int i;
    if (!lex_reject(cmd, ROLLBACK_KEYS, 1)) return 0;
    if (lex_has(cmd, "n") &&
        !lex_uint(lex_require(cmd, "n"), 100, &count)) return 0;
    if (count < 1) {
        err_set("ARG");
        return 0;
    }
    if (!jrn_pop_last(&engine->journal, count, taken)) {
        err_set("ROLLBACK");
        return 0;
    }
    for (i = (int)count - 1; i >= 0; --i) ops_replay(engine, &taken[i]);
    reg_rewind(&engine->registry, count);
    out_addf(out, "OK ROLLBACK n=%" PRId64 " tick=%" PRId64, count,
             engine->registry.tick);
    return 1;
}

int ops_apply(OperationEngine *engine, const Command *cmd, Output *out) {
    if (strcmp(cmd->verb, "INIT") == 0) return ops_init(engine, cmd, out);
    if (strcmp(cmd->verb, "ADD") == 0) return ops_add(engine, cmd, out);
    if (strcmp(cmd->verb, "UPDATE") == 0) return ops_update(engine, cmd, out);
    if (strcmp(cmd->verb, "REMOVE") == 0) return ops_remove(engine, cmd, out);
    if (strcmp(cmd->verb, "ROLLBACK") == 0) return ops_rollback(engine, cmd, out);
    err_set("UNKNOWN");
    return 0;
}
