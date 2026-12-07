#include "common.h"

static const char *FILTER_KEYS[] = {"kind", "zone", "level", "min_util", "max_util",
                                    "sort", "order", "k"};

static int util_before(const Asset *left, const Asset *right, int descending) {
    int64_t a = dom_util(left);
    int64_t b = dom_util(right);
    if (a != b) return descending ? a > b : a < b;
    return strcmp(left->ident, right->ident) < 0;
}

static int cmp_asset_ptr(const void *left, const void *right) {
    const Asset *a = *(const Asset *const *)left;
    const Asset *b = *(const Asset *const *)right;
    return strcmp(a->ident, b->ident);
}

int srch_filter(Registry *reg, const Command *cmd, Output *out) {
    Asset *all[MAX_ASSETS];
    Asset *matched[MAX_ASSETS];
    int total = reg_sorted(reg, all, MAX_ASSETS);
    int count = 0;
    int i;
    int j;
    bool has_kind = lex_has(cmd, "kind") != 0;
    bool has_zone = lex_has(cmd, "zone") != 0;
    bool has_level = lex_has(cmd, "level") != 0;
    bool has_min = lex_has(cmd, "min_util") != 0;
    bool has_max = lex_has(cmd, "max_util") != 0;
    AssetKind kind = KIND_ROAD;
    Zone zone = ZONE_NORTH;
    Level level = LEVEL_LOW;
    int64_t minimum = 0;
    int64_t maximum = 0;
    int64_t limit = 0;
    bool has_limit;
    bool descending;
    int shown;
    if (!lex_reject(cmd, FILTER_KEYS, 8)) return 0;
    if (has_kind && !dom_kind_parse(lex_require(cmd, "kind"), &kind)) return 0;
    if (has_zone && !dom_zone_parse(lex_require(cmd, "zone"), &zone)) return 0;
    if (has_level) {
        const char *text = lex_require(cmd, "level");
        if (text == NULL) return 0;
        if (strcmp(text, "LOW") == 0) level = LEVEL_LOW;
        else if (strcmp(text, "MEDIUM") == 0) level = LEVEL_MEDIUM;
        else if (strcmp(text, "HIGH") == 0) level = LEVEL_HIGH;
        else if (strcmp(text, "CRITICAL") == 0) level = LEVEL_CRITICAL;
        else {
            err_set("ARG");
            return 0;
        }
    }
    if (has_min && !lex_uint(lex_require(cmd, "min_util"), 1000000, &minimum)) return 0;
    if (has_max && !lex_uint(lex_require(cmd, "max_util"), 1000000, &maximum)) return 0;
    if (has_min && has_max && minimum > maximum) {
        err_set("ARG");
        return 0;
    }
    if (lex_has(cmd, "sort") && strcmp(lex_require(cmd, "sort"), "util") != 0 &&
        strcmp(lex_require(cmd, "sort"), "id") != 0) {
        err_set("ARG");
        return 0;
    }
    if (lex_has(cmd, "order") && strcmp(lex_require(cmd, "order"), "asc") != 0 &&
        strcmp(lex_require(cmd, "order"), "desc") != 0) {
        err_set("ARG");
        return 0;
    }
    has_limit = lex_has(cmd, "k") != 0;
    if (has_limit && !lex_uint(lex_require(cmd, "k"), 1000, &limit)) return 0;
    descending = lex_has(cmd, "order") &&
                 strcmp(lex_require(cmd, "order"), "desc") == 0;
    for (i = 0; i < total; ++i) {
        int64_t util = dom_util(all[i]);
        if (has_kind && all[i]->kind != kind) continue;
        if (has_zone && all[i]->zone != zone) continue;
        if (has_level && dom_level(util) != level) continue;
        if (has_min && util < minimum) continue;
        if (has_max && util > maximum) continue;
        matched[count++] = all[i];
    }
    if (lex_has(cmd, "sort") && strcmp(lex_require(cmd, "sort"), "util") == 0) {
        for (i = 1; i < count; ++i) {
            Asset *value = matched[i];
            j = i - 1;
            while (j >= 0 && util_before(value, matched[j], descending)) {
                matched[j + 1] = matched[j];
                --j;
            }
            matched[j + 1] = value;
        }
    } else {
        qsort(matched, (size_t)count, sizeof(Asset *), cmp_asset_ptr);
        if (descending) {
            for (i = 0; i < count / 2; ++i) {
                Asset *swap = matched[i];
                matched[i] = matched[count - 1 - i];
                matched[count - 1 - i] = swap;
            }
        }
    }
    shown = has_limit && limit < count ? (int)limit : count;
    out_addf(out, "FILTER matched=%d shown=%d", count, shown);
    for (i = 0; i < shown; ++i) {
        int64_t util = dom_util(matched[i]);
        out_addf(out, "ASSET id=%s kind=%s zone=%s flow=%" PRId64
                 " capacity=%" PRId64 " util=%" PRId64,
                 matched[i]->ident, dom_kind_name(matched[i]->kind),
                 dom_zone_name(matched[i]->zone), matched[i]->flow,
                 matched[i]->capacity, util);
    }
    return 1;
}
