#include "common.h"

void ops_init(Engine *eng) {
    reg_init(&eng->registry);
    jrn_init(&eng->journal);
    eng->clock = 0;
}

static StatusCode only_key(const PairList *pairs, const char *key) {
    if (!lex_has(pairs, key)) return ST_SYNTAX;
    for (int index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->items[index].key, key) != 0) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode ops_register(Engine *eng, const PairList *pairs, char *out, size_t cap) {
    Item item;
    StatusCode status = dom_build(pairs, eng->registry.sequence + 1, &item);
    if (status != ST_OK) return status;
    if (reg_find(&eng->registry, item.id) != NULL) return ST_DUP_ID;
    if (reg_size(&eng->registry) >= DOM_CAPACITY) return ST_CAPACITY;
    eng->registry.sequence += 1;
    item.seq = eng->registry.sequence;
    status = reg_insert(&eng->registry, &item);
    if (status != ST_OK) return status;
    jrn_create(&eng->journal, &item);
    snprintf(out, cap, "OK REGISTER id=%s total=%d", item.id, reg_size(&eng->registry));
    return ST_OK;
}

StatusCode ops_update(Engine *eng, const PairList *pairs, char *out, size_t cap) {
    ItemPatch patch;
    StatusCode status = dom_patch(pairs, &patch);
    if (status != ST_OK) return status;
    char id[DOM_ID_MAX + 1];
    status = lex_id(lex_get(pairs, "id"), id);
    if (status != ST_OK) return status;
    Item *current = reg_find(&eng->registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    Item fresh = *current;
    if (patch.has_qty) fresh.qty = patch.qty;
    if (patch.has_value) fresh.value = patch.value;
    if (patch.has_expires) fresh.expires = patch.expires;
    jrn_update(&eng->journal, current);
    reg_insert(&eng->registry, &fresh);
    snprintf(out, cap, "OK UPDATE id=%s qty=%" PRId64 " value=%" PRId64
             " expires=%" PRId64, id, fresh.qty, fresh.value, fresh.expires);
    return ST_OK;
}

StatusCode ops_remove(Engine *eng, const PairList *pairs, char *out, size_t cap) {
    StatusCode status = only_key(pairs, "id");
    if (status != ST_OK) return status;
    char id[DOM_ID_MAX + 1];
    status = lex_id(lex_get(pairs, "id"), id);
    if (status != ST_OK) return status;
    Item *current = reg_find(&eng->registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    Item snapshot = *current;
    jrn_remove(&eng->journal, &snapshot);
    reg_remove(&eng->registry, id);
    snprintf(out, cap, "OK REMOVE id=%s total=%d", id, reg_size(&eng->registry));
    return ST_OK;
}

StatusCode ops_tick(Engine *eng, const PairList *pairs, char *out, size_t cap) {
    StatusCode status = only_key(pairs, "n");
    if (status != ST_OK) return status;
    int64_t step = 0;
    status = lex_int(lex_get(pairs, "n"), 0, DOM_CLOCK_MAX, &step);
    if (status != ST_OK) return status;
    if (eng->clock + step > DOM_CLOCK_MAX) return ST_BAD_ARG;
    eng->clock += step;
    snprintf(out, cap, "OK TICK now=%" PRId64, eng->clock);
    return ST_OK;
}

StatusCode ops_rollback(Engine *eng, const PairList *pairs, char *out, size_t cap) {
    StatusCode status = only_key(pairs, "n");
    if (status != ST_OK) return status;
    int64_t count = 0;
    status = lex_int(lex_get(pairs, "n"), 1, DOM_CAPACITY, &count);
    if (status != ST_OK) return status;
    int64_t applied = 0;
    status = jrn_revert(&eng->journal, &eng->registry, count, &applied);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK ROLLBACK n=%" PRId64 " total=%d", applied,
             reg_size(&eng->registry));
    return ST_OK;
}
