#include "common.h"

static const char *const kSortNames[] = {"ID", "CONTRAST", "SCALE", "SEED", "OCTAVES"};
static const char *const kOrderNames[] = {"ASC", "DESC"};
static const char *const kKindKeys[] = {"id", "contrast", "scale", "seed", "octaves"};

static const char *sort_key(int kind) {
    if (kind < 1 || kind > 4) {
        return kKindKeys[0];
    }
    return kKindKeys[kind];
}

StatusCode srch_collect(const FieldPair *fields, int npairs, Criteria *out) {
    Criteria crit;
    memset(&crit, 0, sizeof crit);
    crit.sort_kind = 0;
    const char *raw = lex_field(fields, npairs, "blend");
    if (raw != NULL) {
        StatusCode st = lex_decode_blend(raw, &crit.blend);
        if (st != ST_OK) {
            return st;
        }
        crit.has_blend = true;
    }
    raw = lex_field(fields, npairs, "tiling");
    if (raw != NULL) {
        StatusCode st = lex_decode_tiling(raw, &crit.tiling);
        if (st != ST_OK) {
            return st;
        }
        crit.has_tiling = true;
    }
    raw = lex_field(fields, npairs, "sort");
    if (raw != NULL) {
        int index = 0;
        StatusCode st = lex_decode_mode(raw, kSortNames, 5, &index);
        if (st != ST_OK) {
            return st;
        }
        crit.sort_kind = index;
    }
    raw = lex_field(fields, npairs, "order");
    if (raw != NULL) {
        int index = 0;
        StatusCode st = lex_decode_mode(raw, kOrderNames, 2, &index);
        if (st != ST_OK) {
            return st;
        }
        crit.descending = index == 1;
    }
    raw = lex_field(fields, npairs, "min_contrast");
    if (raw != NULL) {
        StatusCode st = lex_decode_int("min_contrast", raw, &crit.min_contrast);
        if (st != ST_OK) {
            return st;
        }
        crit.has_min = true;
    }
    raw = lex_field(fields, npairs, "max_contrast");
    if (raw != NULL) {
        StatusCode st = lex_decode_int("max_contrast", raw, &crit.max_contrast);
        if (st != ST_OK) {
            return st;
        }
        crit.has_max = true;
    }
    raw = lex_field(fields, npairs, "limit");
    if (raw != NULL) {
        StatusCode st = lex_decode_int("limit", raw, &crit.limit);
        if (st != ST_OK) {
            return st;
        }
        crit.has_limit = true;
    }
    if (crit.has_min && crit.has_max && crit.min_contrast > crit.max_contrast) {
        return ST_BAD_ARG;
    }
    *out = crit;
    return ST_OK;
}

bool srch_matches(const Texture *tex, const Criteria *crit) {
    if (crit->has_blend && tex->blend != crit->blend) {
        return false;
    }
    if (crit->has_tiling && tex->tiling != crit->tiling) {
        return false;
    }
    if (crit->has_min && tex->contrast < crit->min_contrast) {
        return false;
    }
    if (crit->has_max && tex->contrast > crit->max_contrast) {
        return false;
    }
    return true;
}

static int id_order(const Texture *a, const Texture *b) {
    int cmp = strcmp(a->id, b->id);
    return cmp < 0 ? -1 : (cmp > 0 ? 1 : 0);
}

static int srch_compare(const Texture *a, const Texture *b, int kind, bool descending) {
    if (kind == 0) {
        int cmp = id_order(a, b);
        return descending ? -cmp : cmp;
    }
    int64_t left = dom_value_of(a, sort_key(kind));
    int64_t right = dom_value_of(b, sort_key(kind));
    if (left != right) {
        if (descending) {
            return left > right ? -1 : 1;
        }
        return left < right ? -1 : 1;
    }
    return id_order(a, b);
}

void srch_sort(Texture *items, int n, int kind, bool descending) {
    for (int i = 1; i < n; i += 1) {
        Texture key = items[i];
        int j = i - 1;
        while (j >= 0 && srch_compare(&items[j], &key, kind, descending) > 0) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
    }
}

int srch_select(const RegState *reg, const Criteria *crit, Texture *out, int cap) {
    int count = 0;
    for (int i = 0; i < reg->count && count < cap; i += 1) {
        if (srch_matches(&reg->items[i], crit)) {
            out[count] = reg->items[i];
            count += 1;
        }
    }
    srch_sort(out, count, crit->sort_kind, crit->descending);
    if (crit->has_limit && (int64_t)count > crit->limit) {
        count = (int)crit->limit;
    }
    return count;
}

int srch_top_k(const RegState *reg, int kind, int64_t k, Texture *out, int cap) {
    int count = 0;
    for (int i = 0; i < reg->count && count < cap; i += 1) {
        out[count] = reg->items[i];
        count += 1;
    }
    srch_sort(out, count, kind, true);
    if (k >= 0 && (int64_t)count > k) {
        count = (int)k;
    }
    return count;
}
