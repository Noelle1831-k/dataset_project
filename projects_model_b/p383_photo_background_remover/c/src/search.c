/* Predicate resolution, comparison and deterministic id listing. */

#include "common.h"

bool srch_resolve_key(const char *text, char key[16])
{
    char lower[16];
    size_t i = 0;
    while (text[i] != '\0' && i + 1 < sizeof(lower)) {
        lower[i] = (char)tolower((unsigned char)text[i]);
        i += 1;
    }
    lower[i] = '\0';
    if (strcmp(lower, "coverage") == 0 || strcmp(lower, "subject") == 0 ||
        strcmp(lower, "removed") == 0 || strcmp(lower, "w") == 0 ||
        strcmp(lower, "h") == 0) {
        strcpy(key, lower);
        return true;
    }
    return false;
}

bool srch_resolve_op(const char *text, char op[8])
{
    if (strcmp(text, "<") == 0 || strcmp(text, "<=") == 0 ||
        strcmp(text, ">") == 0 || strcmp(text, ">=") == 0 ||
        strcmp(text, "==") == 0) {
        strcpy(op, text);
        return true;
    }
    return false;
}

bool srch_matches(const Photo *photo, const char *key, const char *op, int64_t value)
{
    int64_t left = 0;
    if (strcmp(key, "coverage") == 0) {
        left = met_coverage_bp(photo);
    } else if (strcmp(key, "subject") == 0) {
        left = met_subject_count(photo);
    } else if (strcmp(key, "removed") == 0) {
        left = met_removed_count(photo);
    } else if (strcmp(key, "w") == 0) {
        left = photo->w;
    } else {
        left = photo->h;
    }
    if (strcmp(op, "<") == 0) {
        return left < value;
    }
    if (strcmp(op, "<=") == 0) {
        return left <= value;
    }
    if (strcmp(op, ">") == 0) {
        return left > value;
    }
    if (strcmp(op, ">=") == 0) {
        return left >= value;
    }
    return left == value;
}

static int compare_ids(const void *left, const void *right)
{
    const char *a = *(const char *const *)left;
    const char *b = *(const char *const *)right;
    return strcmp(a, b);
}

int srch_filter(Registry *registry, const char *key, const char *op,
                int64_t value, char *listing, size_t cap)
{
    size_t total = reg_count(registry);
    const char **hits = NULL;
    size_t used = 0;
    if (total > 0) {
        hits = (const char **)malloc(total * sizeof(const char *));
    }
    if (hits == NULL) {
        if (cap > 0) {
            listing[0] = '\0';
        }
        return 0;
    }
    size_t found = 0;
    for (size_t i = 0; i < total; ++i) {
        Photo *photo = reg_get(registry, i);
        if (srch_matches(photo, key, op, value)) {
            hits[found] = photo->id;
            found += 1;
        }
    }
    qsort(hits, found, sizeof(const char *), compare_ids);
    if (found == 0) {
        snprintf(listing, cap, "-");
    } else {
        for (size_t i = 0; i < found && used + 1 < cap; ++i) {
            int written = snprintf(listing + used, cap - used, "%s%s",
                                   i == 0 ? "" : ",", hits[i]);
            if (written < 0) {
                break;
            }
            used += (size_t)written;
        }
    }
    free(hits);
    return (int)found;
}
