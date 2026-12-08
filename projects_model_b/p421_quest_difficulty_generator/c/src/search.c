#include "common.h"

static const char *const FILTER_KEYS[] = {"tier", "min_score", "max_score", "grade"};

static bool srch_known_grade(const char *grade) {
    return strcmp(grade, "EASY") == 0 || strcmp(grade, "NORMAL") == 0 ||
           strcmp(grade, "HARD") == 0 || strcmp(grade, "EPIC") == 0;
}

static int srch_compare(const void *left, const void *right) {
    const Quest *a = (const Quest *)left;
    const Quest *b = (const Quest *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_filter(const Registry *registry, const ParsedLine *line) {
    StatusCode status = lex_require_keys(line, FILTER_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    bool has_tier = false, has_min = false, has_max = false;
    int64_t tier = 0, minimum = 0, maximum = 0;
    if (lex_read_int(line, "tier", 1, 5, 0, &has_tier, &tier) != ST_OK ||
        lex_read_int(line, "min_score", 0, 9999, 0, &has_min, &minimum) != ST_OK ||
        lex_read_int(line, "max_score", 0, 9999, 0, &has_max, &maximum) != ST_OK) {
        return ST_BAD_ARG;
    }
    const char *grade = lex_field_find(line, "grade");
    if (grade != NULL && !srch_known_grade(grade)) {
        return ST_BAD_ARG;
    }
    if (has_min && has_max && minimum > maximum) {
        return ST_BAD_ARG;
    }
    size_t capacity = registry->count;
    Quest *matches = NULL;
    if (capacity > 0) {
        matches = (Quest *)malloc(capacity * sizeof(Quest));
        if (matches == NULL) {
            return ST_BAD_ARG;
        }
    }
    size_t count = 0;
    for (size_t index = 0; index < registry->count; ++index) {
        const Quest *quest = &registry->items[index];
        if (has_tier && quest->tier != tier) {
            continue;
        }
        if (has_min && quest->score < minimum) {
            continue;
        }
        if (has_max && quest->score > maximum) {
            continue;
        }
        if (grade != NULL && strcmp(quest->grade, grade) != 0) {
            continue;
        }
        matches[count] = *quest;
        count += 1;
    }
    if (count > 1) {
        qsort(matches, count, sizeof(Quest), srch_compare);
    }
    printf("OK FILTER count=%zu\n", count);
    for (size_t index = 0; index < count; ++index) {
        printf("QUEST id=%s score=%" PRId64 " grade=%s tier=%" PRId64 "\n",
               matches[index].id, matches[index].score, matches[index].grade,
               matches[index].tier);
    }
    free(matches);
    return ST_OK;
}
