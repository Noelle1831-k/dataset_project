#include "common.h"

StatusCode srch_parse_filter(const Pair *pairs, int count, Criteria *criteria) {
    memset(criteria, 0, sizeof(*criteria));
    const char *value = lex_get(pairs, count, "theme");
    if (value != NULL) {
        if (!dom_valid_theme(value)) return ST_BAD_ARG;
        criteria->has_theme = true;
        strcpy(criteria->theme, value);
    }
    value = lex_get(pairs, count, "status");
    if (value != NULL) {
        if (!dom_valid_status(value)) return ST_BAD_ARG;
        criteria->has_status = true;
        strcpy(criteria->status, value);
    }
    const char *keys[] = {"min_pages", "max_pages", "age"};
    bool *flags[] = {&criteria->has_min_pages, &criteria->has_max_pages, &criteria->has_age};
    int64_t *targets[] = {&criteria->min_pages, &criteria->max_pages, &criteria->age};
    for (int i = 0; i < 3; i++) {
        value = lex_get(pairs, count, keys[i]);
        if (value == NULL) continue;
        int64_t number = 0;
        if (!lex_parse_i64(value, &number) || number < 0) return ST_BAD_ARG;
        *flags[i] = true;
        *targets[i] = number;
    }
    return ST_OK;
}

static int compare_id(const void *left, const void *right) {
    const Story *a = (const Story *)left;
    const Story *b = (const Story *)right;
    return strcmp(a->story_id, b->story_id);
}

int srch_filter(Registry *registry, const Criteria *criteria, Story *out) {
    int used = 0;
    for (int i = 0; i < registry->count; i++) {
        const Story *story = &registry->items[i];
        if (criteria->has_theme && strcmp(story->theme, criteria->theme) != 0) continue;
        if (criteria->has_status && strcmp(story->status, criteria->status) != 0) continue;
        if (criteria->has_min_pages && story->pages < criteria->min_pages) continue;
        if (criteria->has_max_pages && story->pages > criteria->max_pages) continue;
        if (criteria->has_age && !(story->min_age <= criteria->age
            && criteria->age <= story->max_age)) continue;
        out[used++] = *story;
    }
    qsort(out, (size_t)used, sizeof(Story), compare_id);
    return used;
}

static int compare_rank(const void *left, const void *right) {
    const Story *a = (const Story *)left;
    const Story *b = (const Story *)right;
    int64_t score_a = dom_score(a);
    int64_t score_b = dom_score(b);
    if (score_a != score_b) return score_a > score_b ? -1 : 1;
    if (a->rating_count != b->rating_count) return a->rating_count > b->rating_count ? -1 : 1;
    if (a->pages != b->pages) return a->pages > b->pages ? -1 : 1;
    return strcmp(a->story_id, b->story_id);
}

int srch_leaderboard(Registry *registry, int64_t limit, Story *out) {
    int used = 0;
    for (int i = 0; i < registry->count; i++) {
        if (registry->items[i].rating_count > 0) out[used++] = registry->items[i];
    }
    qsort(out, (size_t)used, sizeof(Story), compare_rank);
    if (limit < used) return (int)limit;
    return used;
}
