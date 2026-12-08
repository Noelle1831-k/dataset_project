#include "common.h"

static int compare_id(const void *left, const void *right) {
    const Project *a = (const Project *)left;
    const Project *b = (const Project *)right;
    return strcmp(a->id, b->id);
}

static int compare_rank(const void *left, const void *right) {
    const Project *a = (const Project *)left;
    const Project *b = (const Project *)right;
    int64_t score_a = met_score(a);
    int64_t score_b = met_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    if (a->complexity != b->complexity) {
        return a->complexity < b->complexity ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

size_t srch_filter(const Project *projects, size_t count, const char *field_name,
                   int64_t minimum, int64_t maximum, Project **output) {
    *output = NULL;
    size_t matched = 0;
    for (size_t index = 0; index < count; ++index) {
        int64_t value = dom_field_value(&projects[index], field_name);
        if (value >= minimum && value <= maximum) {
            matched += 1;
        }
    }
    if (matched == 0) {
        return 0;
    }
    Project *rows = (Project *)malloc(matched * sizeof(Project));
    if (rows == NULL) {
        return 0;
    }
    size_t cursor = 0;
    for (size_t index = 0; index < count; ++index) {
        int64_t value = dom_field_value(&projects[index], field_name);
        if (value >= minimum && value <= maximum) {
            rows[cursor++] = projects[index];
        }
    }
    qsort(rows, matched, sizeof(Project), compare_id);
    *output = rows;
    return matched;
}

size_t srch_leaderboard(const Project *projects, size_t count, int limit, Project **output) {
    *output = NULL;
    if (count == 0) {
        return 0;
    }
    Project *rows = (Project *)malloc(count * sizeof(Project));
    if (rows == NULL) {
        return 0;
    }
    memcpy(rows, projects, count * sizeof(Project));
    qsort(rows, count, sizeof(Project), compare_rank);
    *output = rows;
    size_t selected = (size_t)limit < count ? (size_t)limit : count;
    return selected;
}
