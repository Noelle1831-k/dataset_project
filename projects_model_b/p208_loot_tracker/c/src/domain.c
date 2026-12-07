#include "common.h"

const char *const DOM_CATEGORIES[6] = {"WEAPON", "ARMOR", "POTION",
                                       "MATERIAL", "QUEST", "MISC"};
const char *const DOM_STATUSES[2] = {"ACTIVE", "EXPIRED"};
const char *const DOM_SORT_KEYS[3] = {"value", "qty", "total"};

const char *dom_status(const Item *item, int64_t clock) {
    if (item->expires != 0 && item->expires <= clock) return DOM_STATUSES[1];
    return DOM_STATUSES[0];
}

int64_t dom_total(const Item *item) {
    return item->qty * item->value;
}

StatusCode dom_format(const Item *item, int64_t clock, char *out, size_t cap) {
    int written = snprintf(out, cap,
                           "id=%s cat=%s qty=%" PRId64 " value=%" PRId64
                           " expires=%" PRId64 " status=%s",
                           item->id, item->category, item->qty, item->value,
                           item->expires, dom_status(item, clock));
    if (written < 0 || (size_t)written >= cap) return ST_INTERNAL;
    return ST_OK;
}

StatusCode dom_build(const PairList *pairs, int64_t seq, Item *out) {
    const char *id = lex_get(pairs, "id");
    const char *category = lex_get(pairs, "cat");
    const char *qty = lex_get(pairs, "qty");
    const char *value = lex_get(pairs, "value");
    const char *expires = lex_get(pairs, "expires");
    if (id == NULL || category == NULL || qty == NULL || value == NULL) {
        return ST_SYNTAX;
    }
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->items[index].key;
        if (strcmp(key, "id") != 0 && strcmp(key, "cat") != 0 &&
            strcmp(key, "qty") != 0 && strcmp(key, "value") != 0 &&
            strcmp(key, "expires") != 0) {
            return ST_BAD_ARG;
        }
    }
    memset(out, 0, sizeof(Item));
    StatusCode status = lex_id(id, out->id);
    if (status != ST_OK) return status;
    int category_index = 0;
    status = lex_enum(category, DOM_CATEGORIES, 6, &category_index);
    if (status != ST_OK) return status;
    snprintf(out->category, sizeof(out->category), "%s", DOM_CATEGORIES[category_index]);
    status = lex_int(qty, DOM_QTY_MIN, DOM_QTY_MAX, &out->qty);
    if (status != ST_OK) return status;
    status = lex_int(value, DOM_VALUE_MIN, DOM_VALUE_MAX, &out->value);
    if (status != ST_OK) return status;
    if (expires != NULL) {
        status = lex_int(expires, 0, DOM_EXPIRES_MAX, &out->expires);
        if (status != ST_OK) return status;
    }
    out->seq = seq;
    return ST_OK;
}

StatusCode dom_patch(const PairList *pairs, ItemPatch *out) {
    memset(out, 0, sizeof(ItemPatch));
    if (!lex_has(pairs, "id")) return ST_SYNTAX;
    for (int index = 0; index < pairs->count; ++index) {
        const char *key = pairs->items[index].key;
        if (strcmp(key, "id") != 0 && strcmp(key, "qty") != 0 &&
            strcmp(key, "value") != 0 && strcmp(key, "expires") != 0) {
            return ST_BAD_ARG;
        }
    }
    StatusCode status = ST_OK;
    const char *raw = lex_get(pairs, "qty");
    if (raw != NULL) {
        status = lex_int(raw, DOM_QTY_MIN, DOM_QTY_MAX, &out->qty);
        if (status != ST_OK) return status;
        out->has_qty = true;
    }
    raw = lex_get(pairs, "value");
    if (raw != NULL) {
        status = lex_int(raw, DOM_VALUE_MIN, DOM_VALUE_MAX, &out->value);
        if (status != ST_OK) return status;
        out->has_value = true;
    }
    raw = lex_get(pairs, "expires");
    if (raw != NULL) {
        status = lex_int(raw, 0, DOM_EXPIRES_MAX, &out->expires);
        if (status != ST_OK) return status;
        out->has_expires = true;
    }
    if (!out->has_qty && !out->has_value && !out->has_expires) return ST_SYNTAX;
    return ST_OK;
}
