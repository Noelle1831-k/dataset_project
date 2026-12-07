#include "common.h"

static const char *const FILTER_FIELDS[] = {
    "kind", "style", "layer", "minx", "maxx", "sort", "order", "limit", NULL
};

static StatusCode optional_word(const FieldMap *fields, const char *key,
                                const char *const *allowed, char *out, bool *present) {
    *present = false;
    if (!lex_fields_has(fields, key)) return ST_OK;
    char word[25];
    StatusCode status = lex_decode_word(lex_fields_get(fields, key), 24, word);
    if (status != ST_OK) return status;
    for (size_t i = 0; allowed[i] != NULL; ++i) {
        if (strcmp(word, allowed[i]) == 0) {
            strcpy(out, word);
            *present = true;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

static StatusCode optional_int(const FieldMap *fields, const char *key, int64_t low,
                               int64_t high, int64_t *out, bool *present) {
    *present = false;
    if (!lex_fields_has(fields, key)) return ST_OK;
    *present = true;
    return lex_decode_int(lex_fields_get(fields, key), low, high, out);
}

static bool before(const Element *a, const Element *b, const char *key, const char *order) {
    if (strcmp(key, "id") == 0) {
        int cmp = strcmp(a->id, b->id);
        return strcmp(order, "desc") == 0 ? cmp > 0 : cmp < 0;
    }
    int64_t av = strcmp(key, "x") == 0 ? a->x : strcmp(key, "y") == 0 ? a->y
               : strcmp(key, "area") == 0 ? dom_area(a) : a->layer;
    int64_t bv = strcmp(key, "x") == 0 ? b->x : strcmp(key, "y") == 0 ? b->y
               : strcmp(key, "area") == 0 ? dom_area(b) : b->layer;
    if (av != bv) return strcmp(order, "desc") == 0 ? av > bv : av < bv;
    return strcmp(a->id, b->id) < 0;
}

StatusCode srch_query(const Registry *reg, const FieldMap *fields, Element **out,
                      size_t *count) {
    StatusCode status = lex_fields_require(fields, FILTER_FIELDS, (const char *const[]){ NULL });
    if (status != ST_OK) return status;
    char kind[8], style[8], sort_key[8], order[8];
    bool has_kind, has_style, has_layer, has_min, has_max, has_limit;
    bool has_sort, has_order;
    int64_t layer = 0, minx = 0, maxx = 0, limit = 0;
    status = optional_word(fields, "kind", (const char *const[]){ "shape", "icon", "image", "label", NULL },
                           kind, &has_kind);
    if (status != ST_OK) return status;
    status = optional_word(fields, "style", (const char *const[]){ "flat", "outline", "shadow", "accent", NULL },
                           style, &has_style);
    if (status != ST_OK) return status;
    status = optional_int(fields, "layer", 0, 99, &layer, &has_layer);
    if (status == ST_OK) status = optional_int(fields, "minx", 0, 10000, &minx, &has_min);
    if (status == ST_OK) status = optional_int(fields, "maxx", 0, 10000, &maxx, &has_max);
    if (status != ST_OK) return status;
    if (has_min && has_max && minx > maxx) return ST_BAD_ARG;
    status = optional_word(fields, "sort", (const char *const[]){ "id", "x", "y", "area", "layer", NULL },
                           sort_key, &has_sort);
    if (status != ST_OK) return status;
    if (!has_sort) strcpy(sort_key, "id");
    status = optional_word(fields, "order", (const char *const[]){ "asc", "desc", NULL },
                           order, &has_order);
    if (status != ST_OK) return status;
    if (!has_order) strcpy(order, "asc");
    status = optional_int(fields, "limit", 0, 1000, &limit, &has_limit);
    if (status != ST_OK) return status;

    *out = NULL;
    *count = 0;
    size_t max = reg_count(reg);
    Element *matches = max ? (Element *)malloc(max * sizeof(Element)) : NULL;
    if (max && !matches) return ST_BAD_ARG;
    size_t used = 0;
    for (size_t i = 0; i < max; ++i) {
        const Element *entry = &reg->items[i];
        if (has_kind && strcmp(entry->kind, kind) != 0) continue;
        if (has_style && strcmp(entry->style, style) != 0) continue;
        if (has_layer && entry->layer != layer) continue;
        if (has_min && entry->x < minx) continue;
        if (has_max && entry->x > maxx) continue;
        matches[used++] = *entry;
    }
    for (size_t i = 1; i < used; ++i) {
        Element hold = matches[i];
        size_t j = i;
        while (j > 0 && before(&hold, &matches[j - 1], sort_key, order)) {
            matches[j] = matches[j - 1];
            j -= 1;
        }
        matches[j] = hold;
    }
    if (has_limit && (size_t)limit < used) used = (size_t)limit;
    *out = matches;
    *count = used;
    return ST_OK;
}
