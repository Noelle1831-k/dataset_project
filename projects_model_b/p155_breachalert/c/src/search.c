#include "common.h"

static bool srch_string_field(const char *key) {
    return strcmp(key, "id") == 0 || strcmp(key, "asset") == 0 ||
           strcmp(key, "category") == 0 || strcmp(key, "status") == 0;
}

static bool srch_numeric_field(const char *key) {
    return strcmp(key, "severity") == 0 || strcmp(key, "confidence") == 0 ||
           strcmp(key, "score") == 0 || strcmp(key, "alert") == 0;
}

static const char *srch_text(const Finding *finding, const char *key) {
    if (strcmp(key, "id") == 0) {
        return finding->id;
    }
    if (strcmp(key, "asset") == 0) {
        return finding->asset;
    }
    if (strcmp(key, "category") == 0) {
        return finding->category;
    }
    return finding->status;
}

static long long srch_number(const Finding *finding, const char *key) {
    if (strcmp(key, "severity") == 0) {
        return finding->severity;
    }
    if (strcmp(key, "confidence") == 0) {
        return finding->confidence;
    }
    if (strcmp(key, "score") == 0) {
        return finding->score;
    }
    return finding->alert;
}

bool srch_parse_filters(char tokens[][MAX_TOKEN], int count,
                        FilterPredicate *predicates, int *predicate_count,
                        char *error) {
    *predicate_count = 0;
    if (count > 4) {
        snprintf(error, 32, "ARG");
        return false;
    }
    for (int i = 0; i < count; i++) {
        FilterPredicate predicate;
        memset(&predicate, 0, sizeof(predicate));
        if (!lex_parse_filter(tokens[i], predicate.key, predicate.op,
                              predicate.text)) {
            snprintf(error, 32, "ARG");
            return false;
        }
        if (!srch_string_field(predicate.key) &&
            !srch_numeric_field(predicate.key)) {
            snprintf(error, 32, "FIELD");
            return false;
        }
        if (srch_string_field(predicate.key)) {
            if (strcmp(predicate.op, "=") != 0) {
                snprintf(error, 32, "ARG");
                return false;
            }
            predicate.is_string = true;
        } else {
            int valid = 0;
            predicate.numeric = lex_parse_int(predicate.text, &valid);
            if (!valid) {
                snprintf(error, 32, "ARG");
                return false;
            }
        }
        predicates[(*predicate_count)++] = predicate;
    }
    return true;
}

bool srch_matches(const Finding *finding, const FilterPredicate *predicates,
                  int count) {
    for (int i = 0; i < count; i++) {
        const FilterPredicate *predicate = &predicates[i];
        if (predicate->is_string) {
            if (strcmp(srch_text(finding, predicate->key),
                       predicate->text) != 0) {
                return false;
            }
            continue;
        }
        long long actual = srch_number(finding, predicate->key);
        if (strcmp(predicate->op, "=") == 0 && actual != predicate->numeric) {
            return false;
        }
        if (strcmp(predicate->op, ">=") == 0 && actual < predicate->numeric) {
            return false;
        }
        if (strcmp(predicate->op, "<=") == 0 && actual > predicate->numeric) {
            return false;
        }
        if (strcmp(predicate->op, ">") == 0 && actual <= predicate->numeric) {
            return false;
        }
        if (strcmp(predicate->op, "<") == 0 && actual >= predicate->numeric) {
            return false;
        }
    }
    return true;
}

int srch_filter(const Registry *reg, const FilterPredicate *predicates,
                int count, Finding **rows) {
    int capacity = reg->count > 0 ? reg->count : 1;
    Finding *sorted = malloc((size_t)capacity * sizeof(Finding));
    *rows = malloc((size_t)capacity * sizeof(Finding));
    if (sorted == NULL || *rows == NULL) {
        free(sorted);
        free(*rows);
        *rows = NULL;
        return 0;
    }
    reg_sorted(reg, sorted);
    int found = 0;
    for (int i = 0; i < reg->count; i++) {
        if (srch_matches(&sorted[i], predicates, count)) {
            (*rows)[found++] = sorted[i];
        }
    }
    free(sorted);
    return found;
}

static int srch_compare_rank(const void *left, const void *right) {
    const Finding *a = left;
    const Finding *b = right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->severity != b->severity) {
        return a->severity > b->severity ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_leaderboard(const Registry *reg, long long top, Finding **rows) {
    int capacity = reg->count > 0 ? reg->count : 1;
    *rows = malloc((size_t)capacity * sizeof(Finding));
    if (*rows == NULL) {
        return 0;
    }
    reg_sorted(reg, *rows);
    qsort(*rows, (size_t)reg->count, sizeof(Finding), srch_compare_rank);
    int amount = top < reg->count ? (int)top : reg->count;
    return amount;
}
