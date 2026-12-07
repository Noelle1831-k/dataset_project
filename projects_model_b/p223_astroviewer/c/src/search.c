#include "common.h"

static const char *const FILTER_KEYS[7] = {
    "kind", "maglo", "maghi", "declo", "dechi", "sort", "limit"
};
static const char *const TOP_KEYS[2] = {"n", "metric"};
static const char *const SORT_WORDS[4] = {"mag", "ra", "id", "name"};
static const char *const METRIC_WORDS[4] = {"bright", "dim", "north", "south"};

static int srch_word_index(const char *const *words, int count, const char *value) {
    for (int i = 0; i < count; ++i) {
        if (strcmp(words[i], value) == 0) {
            return i;
        }
    }
    return -1;
}

static int srch_compare(const Entity *left, const Entity *right, int mode) {
    int cmp;
    if (mode == 0 && left->mag != right->mag) {
        return left->mag < right->mag ? -1 : 1;
    }
    if (mode == 1 && left->ra != right->ra) {
        return left->ra < right->ra ? -1 : 1;
    }
    if (mode == 3) {
        cmp = strcmp(left->name, right->name);
        if (cmp != 0) {
            return cmp < 0 ? -1 : 1;
        }
    }
    cmp = strcmp(left->oid, right->oid);
    return cmp < 0 ? -1 : (cmp > 0 ? 1 : 0);
}

static int srch_rank_compare(const Entity *left, const Entity *right, int metric) {
    int cmp;
    if (metric == 0 && left->mag != right->mag) {
        return left->mag < right->mag ? -1 : 1;
    }
    if (metric == 1 && left->mag != right->mag) {
        return left->mag > right->mag ? -1 : 1;
    }
    if (metric == 2 && left->dec != right->dec) {
        return left->dec > right->dec ? -1 : 1;
    }
    if (metric == 3 && left->dec != right->dec) {
        return left->dec < right->dec ? -1 : 1;
    }
    cmp = strcmp(left->oid, right->oid);
    return cmp < 0 ? -1 : (cmp > 0 ? 1 : 0);
}

static void srch_sort(Entity *items, int count, int mode) {
    for (int i = 1; i < count; ++i) {
        Entity key = items[i];
        int j = i - 1;
        while (j >= 0 && srch_compare(&items[j], &key, mode) > 0) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
    }
}

static void srch_rank_sort(Entity *items, int count, int metric) {
    for (int i = 1; i < count; ++i) {
        Entity key = items[i];
        int j = i - 1;
        while (j >= 0 && srch_rank_compare(&items[j], &key, metric) > 0) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
    }
}

StatusCode srch_parse_filter(TokenList *tokens, FilterSpec *out, Fault *fault) {
    PairSet pairs;
    const char *value;
    int mode;
    out->has_kind = false;
    out->kind = KIND_STAR;
    out->maglo = MAG_MIN;
    out->maghi = MAG_MAX;
    out->declo = DEC_MIN;
    out->dechi = DEC_MAX;
    out->limit = ASTRA_LIMIT_MAX;
    memcpy(out->mode, "mag", 4);
    if (lex_parse_pairs(tokens, FILTER_KEYS, 7, &pairs, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = pair_get(&pairs, "kind");
    if (value != NULL) {
        out->has_kind = true;
        if (lex_decode_kind(value, &out->kind, fault) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    value = pair_get(&pairs, "maglo");
    if (value != NULL && lex_decode_int(value, MAG_MIN, MAG_MAX, &out->maglo, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = pair_get(&pairs, "maghi");
    if (value != NULL && lex_decode_int(value, MAG_MIN, MAG_MAX, &out->maghi, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = pair_get(&pairs, "declo");
    if (value != NULL && lex_decode_int(value, DEC_MIN, DEC_MAX, &out->declo, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = pair_get(&pairs, "dechi");
    if (value != NULL && lex_decode_int(value, DEC_MIN, DEC_MAX, &out->dechi, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    value = pair_get(&pairs, "sort");
    if (value != NULL) {
        mode = srch_word_index(SORT_WORDS, 4, value);
        if (mode < 0) {
            fault_raise(fault, "ARG");
            return ST_BAD_ARG;
        }
        memcpy(out->mode, SORT_WORDS[mode], strlen(SORT_WORDS[mode]) + 1);
    }
    if (srch_word_index(SORT_WORDS, 4, out->mode) < 0) {
        fault_raise(fault, "ARG");
        return ST_BAD_ARG;
    }
    value = pair_get(&pairs, "limit");
    if (value != NULL && lex_decode_int(value, 1, ASTRA_LIMIT_MAX, &out->limit, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (out->maglo > out->maghi || out->declo > out->dechi) {
        fault_raise(fault, "RANGE");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

int srch_apply_filter(const Registry *reg, const FilterSpec *spec, Entity *out, int cap) {
    int matched = 0;
    for (int i = 0; i < reg->live; ++i) {
        const Entity *ent = &reg->items[i];
        if (spec->has_kind && ent->kind != spec->kind) {
            continue;
        }
        if (ent->mag < spec->maglo || ent->mag > spec->maghi) {
            continue;
        }
        if (ent->dec < spec->declo || ent->dec > spec->dechi) {
            continue;
        }
        if (matched < cap) {
            out[matched] = *ent;
        }
        matched += 1;
    }
    if (matched > cap) {
        matched = cap;
    }
    int mode = srch_word_index(SORT_WORDS, 4, spec->mode);
    if (mode < 0) {
        mode = 0;
    }
    srch_sort(out, matched, mode);
    return matched;
}

StatusCode srch_run_filter(const Registry *reg, TokenList *tokens, Fault *fault) {
    Entity hits[ASTRA_CAPACITY];
    char row[ASTRA_ROW_MAX];
    FilterSpec spec;
    if (srch_parse_filter(tokens, &spec, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    int matched = srch_apply_filter(reg, &spec, hits, ASTRA_CAPACITY);
    int shown = matched;
    if (spec.limit < (int64_t)shown) {
        shown = (int)spec.limit;
    }
    printf("OK FILTER matched=%d shown=%d\n", matched, shown);
    for (int i = 0; i < shown; ++i) {
        dom_render_row(&hits[i], row, sizeof row);
        printf("%s\n", row);
    }
    printf("END FILTER\n");
    return ST_OK;
}

StatusCode srch_run_top(const Registry *reg, TokenList *tokens, Fault *fault) {
    Entity ranked[ASTRA_CAPACITY];
    PairSet pairs;
    int64_t count = 0;
    int metric;
    const char *word;
    if (lex_parse_pairs(tokens, TOP_KEYS, 2, &pairs, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_require_keys(&pairs, TOP_KEYS, 2, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_decode_int(pair_get(&pairs, "n"), 1, ASTRA_TOP_MAX, &count, fault) != ST_OK) {
        return ST_BAD_ARG;
    }
    word = pair_get(&pairs, "metric");
    metric = srch_word_index(METRIC_WORDS, 4, word);
    if (metric < 0) {
        fault_raise(fault, "ARG");
        return ST_BAD_ARG;
    }
    if (reg->live == 0) {
        fault_raise(fault, "EMPTY");
        return ST_EMPTY;
    }
    for (int i = 0; i < reg->live; ++i) {
        ranked[i] = reg->items[i];
    }
    srch_rank_sort(ranked, reg->live, metric);
    int shown = reg->live;
    if (count < (int64_t)shown) {
        shown = (int)count;
    }
    printf("OK TOP n=%" PRId64 " shown=%d\n", count, shown);
    for (int i = 0; i < shown; ++i) {
        printf("RANK pos=%d id=%s mag=%" PRId64 "\n", i + 1, ranked[i].oid, ranked[i].mag);
    }
    printf("END TOP\n");
    return ST_OK;
}
