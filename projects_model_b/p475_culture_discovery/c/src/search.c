#include "common.h"

static const char *const SEARCH_KEYS[] = {
    "region", "medium", "tag", "min_score", "max_score",
    "year_from", "year_to", "sort", "limit"
};

static bool optional_int(const FieldMap *fields, const char *key, int64_t fallback,
                         int64_t minimum, int64_t maximum, int64_t *value) {
    const char *text = lex_get(fields, key);
    if (text == NULL) {
        *value = fallback;
        return true;
    }
    return lex_int(text, minimum, maximum, value);
}

static int cmp_ident(const void *left, const void *right) {
    const CultureItem *a = left;
    const CultureItem *b = right;
    return strcmp(a->ident, b->ident);
}

static int cmp_score_desc(const void *left, const void *right) {
    const CultureItem *a = left;
    const CultureItem *b = right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static int cmp_score_asc(const void *left, const void *right) {
    const CultureItem *a = left;
    const CultureItem *b = right;
    if (a->score != b->score) {
        return a->score < b->score ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

static int cmp_year(const void *left, const void *right) {
    const CultureItem *a = left;
    const CultureItem *b = right;
    if (a->year != b->year) {
        return a->year < b->year ? -1 : 1;
    }
    return strcmp(a->ident, b->ident);
}

StatusCode srch_run(const Registry *registry, const FieldMap *fields,
                    CultureItem *rows, int row_capacity, int *matched, int *shown) {
    if (!lex_check_keys(fields, SEARCH_KEYS, 9)) {
        return ST_BAD_ARG;
    }
    char region[17];
    const char *region_ptr = NULL;
    const char *text = lex_get(fields, "region");
    if (text != NULL) {
        if (!lex_slug(text, 16, region, sizeof(region))) {
            return ST_BAD_ARG;
        }
        region_ptr = region;
    }
    const char *medium = lex_get(fields, "medium");
    if (medium != NULL && !dom_medium(medium)) {
        return ST_BAD_ARG;
    }
    char tag[13];
    const char *tag_ptr = NULL;
    text = lex_get(fields, "tag");
    if (text != NULL) {
        if (!lex_slug(text, 12, tag, sizeof(tag))) {
            return ST_BAD_ARG;
        }
        tag_ptr = tag;
    }
    int64_t low = 0;
    int64_t high = 10000;
    int64_t year_low = 1000;
    int64_t year_high = 2100;
    int64_t limit = 100;
    if (!optional_int(fields, "min_score", 0, 0, 10000, &low) ||
        !optional_int(fields, "max_score", 10000, 0, 10000, &high) ||
        !optional_int(fields, "year_from", 1000, 1000, 2100, &year_low) ||
        !optional_int(fields, "year_to", 2100, 1000, 2100, &year_high) ||
        !optional_int(fields, "limit", 100, 1, 100, &limit)) {
        return ST_BAD_ARG;
    }
    const char *mode = lex_get(fields, "sort");
    if (mode == NULL) {
        mode = "id_asc";
    }
    if (strcmp(mode, "score_desc") != 0 && strcmp(mode, "score_asc") != 0 &&
        strcmp(mode, "year_asc") != 0 && strcmp(mode, "id_asc") != 0) {
        return ST_BAD_ARG;
    }
    if (low > high || year_low > year_high) {
        return ST_BAD_ARG;
    }
    int found = 0;
    for (int index = 0; index < reg_count(registry); index++) {
        const CultureItem *item = reg_at(registry, index);
        if (item->score < low || item->score > high) {
            continue;
        }
        if (item->year < year_low || item->year > year_high) {
            continue;
        }
        if (region_ptr != NULL && strcmp(item->region, region_ptr) != 0) {
            continue;
        }
        if (medium != NULL && strcmp(item->medium, medium) != 0) {
            continue;
        }
        bool has_tag = tag_ptr == NULL;
        for (int scan = 0; scan < item->tag_count && !has_tag; scan++) {
            if (strcmp(item->tags[scan], tag_ptr) == 0) {
                has_tag = true;
            }
        }
        if (!has_tag || found >= row_capacity) {
            continue;
        }
        rows[found++] = *item;
    }
    int (*compare)(const void *, const void *) = cmp_ident;
    if (strcmp(mode, "score_desc") == 0) {
        compare = cmp_score_desc;
    } else if (strcmp(mode, "score_asc") == 0) {
        compare = cmp_score_asc;
    } else if (strcmp(mode, "year_asc") == 0) {
        compare = cmp_year;
    }
    qsort(rows, (size_t)found, sizeof(CultureItem), compare);
    *matched = found;
    *shown = found < (int)limit ? found : (int)limit;
    return ST_OK;
}
