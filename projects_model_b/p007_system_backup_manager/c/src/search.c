#include "common.h"

static int srch_field = 0;
static int srch_descending = 0;

static int srch_compare(const void *left, const void *right) {
    const Archive *a = (const Archive *)left;
    const Archive *b = (const Archive *)right;
    int cmp = 0;
    if (srch_field == 1) {
        cmp = (a->size > b->size) - (a->size < b->size);
    } else if (srch_field == 2) {
        cmp = (a->ratio > b->ratio) - (a->ratio < b->ratio);
    } else {
        cmp = strcmp(a->ident, b->ident);
    }
    if (cmp == 0) {
        return strcmp(a->ident, b->ident);
    }
    return srch_descending ? -cmp : cmp;
}

static void srch_lower(char *text) {
    for (char *p = text; *p != '\0'; p++) {
        if (*p >= 'A' && *p <= 'Z') {
            *p = (char)(*p - 'A' + 'a');
        }
    }
}

StatusCode srch_parse_filter(const ArgList *args, FilterCriteria *criteria,
                             char err[LEX_ERR_MAX]) {
    static const char *const FILTER_KEYS[] = {
        "mode", "min", "max", "target", "sort", "dir", "topk"
    };
    if (lex_check_keys(args, FILTER_KEYS, 7, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(criteria, 0, sizeof(FilterCriteria));
    strcpy(criteria->mode, "ALL");
    criteria->min_size = 0;
    criteria->max_size = DOM_SIZE_MAX;
    strcpy(criteria->sort, "id");
    strcpy(criteria->dir, "asc");
    if (lex_has(args, "mode")) {
        const char *text = lex_value(args, "mode");
        if (strlen(text) >= sizeof(criteria->mode)) {
            snprintf(err, LEX_ERR_MAX, "BAD_ARG");
            return ST_BAD_ARG;
        }
        strcpy(criteria->mode, text);
        for (char *p = criteria->mode; *p != '\0'; p++) {
            if (*p >= 'a' && *p <= 'z') {
                *p = (char)(*p - 'a' + 'A');
            }
        }
        if (strcmp(criteria->mode, "ALL") != 0 &&
            strcmp(criteria->mode, "FULL") != 0 &&
            strcmp(criteria->mode, "INCR") != 0) {
            snprintf(err, LEX_ERR_MAX, "BAD_ARG");
            return ST_BAD_ARG;
        }
    }
    if (lex_has(args, "min") && lex_decode_bounded(lex_value(args, "min"), 0,
            DOM_SIZE_MAX, &criteria->min_size, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_has(args, "max") && lex_decode_bounded(lex_value(args, "max"), 0,
            DOM_SIZE_MAX, &criteria->max_size, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (criteria->min_size > criteria->max_size) {
        snprintf(err, LEX_ERR_MAX, "RANGE");
        return ST_BAD_ARG;
    }
    if (lex_has(args, "target")) {
        criteria->has_target = 1;
        criteria->target = lex_value(args, "target");
    }
    if (lex_has(args, "sort")) {
        const char *text = lex_value(args, "sort");
        if (strlen(text) >= sizeof(criteria->sort)) {
            snprintf(err, LEX_ERR_MAX, "BAD_SORT");
            return ST_BAD_ARG;
        }
        strcpy(criteria->sort, text);
        srch_lower(criteria->sort);
        if (strcmp(criteria->sort, "id") != 0 &&
            strcmp(criteria->sort, "size") != 0 &&
            strcmp(criteria->sort, "ratio") != 0) {
            snprintf(err, LEX_ERR_MAX, "BAD_SORT");
            return ST_BAD_ARG;
        }
    }
    if (lex_has(args, "dir")) {
        const char *text = lex_value(args, "dir");
        if (strlen(text) >= sizeof(criteria->dir)) {
            snprintf(err, LEX_ERR_MAX, "BAD_ARG");
            return ST_BAD_ARG;
        }
        strcpy(criteria->dir, text);
        srch_lower(criteria->dir);
        if (strcmp(criteria->dir, "asc") != 0 &&
            strcmp(criteria->dir, "desc") != 0) {
            snprintf(err, LEX_ERR_MAX, "BAD_ARG");
            return ST_BAD_ARG;
        }
    }
    if (lex_has(args, "topk") && lex_decode_bounded(lex_value(args, "topk"), 0,
            SRCH_TOPK_MAX, &criteria->topk, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    criteria->has_topk = lex_has(args, "topk");
    return ST_OK;
}

size_t srch_select(const Archive *items, size_t count,
                   const FilterCriteria *criteria, Archive **out) {
    *out = NULL;
    if (count == 0) {
        return 0;
    }
    Archive *rows = malloc(count * sizeof(Archive));
    if (rows == NULL) {
        return 0;
    }
    size_t kept = 0;
    for (size_t i = 0; i < count; i++) {
        const Archive *item = &items[i];
        if (strcmp(criteria->mode, "ALL") != 0 &&
            strcmp(item->mode, criteria->mode) != 0) {
            continue;
        }
        if (item->size < criteria->min_size || item->size > criteria->max_size) {
            continue;
        }
        if (criteria->has_target && strstr(item->target, criteria->target) == NULL) {
            continue;
        }
        rows[kept] = *item;
        kept += 1;
    }
    if (kept > 1) {
        srch_field = strcmp(criteria->sort, "size") == 0 ? 1 :
                     (strcmp(criteria->sort, "ratio") == 0 ? 2 : 0);
        srch_descending = strcmp(criteria->dir, "desc") == 0;
        qsort(rows, kept, sizeof(Archive), srch_compare);
    }
    if (criteria->has_topk && (int64_t)kept > criteria->topk) {
        kept = (size_t)criteria->topk;
    }
    *out = rows;
    return kept;
}
