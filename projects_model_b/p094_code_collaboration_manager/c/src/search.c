#include "common.h"

static int srch_compare(const void *left, const void *right)
{
    const Workspace *a = (const Workspace *)left;
    const Workspace *b = (const Workspace *)right;
    int64_t score_a = met_score(a);
    int64_t score_b = met_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

StatusCode srch_status_filter(const char *raw, char *out, size_t out_size)
{
    char upper[DOM_STATUS_MAX + 1];
    size_t length = strlen(raw);
    if (length > DOM_STATUS_MAX) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        upper[index] = (char)toupper((unsigned char)raw[index]);
    }
    upper[length] = '\0';
    if (strcmp(upper, "ALL") == 0) {
        out[0] = '\0';
        return ST_OK;
    }
    if (strcmp(upper, "OPEN") != 0 && strcmp(upper, "REVIEW") != 0 &&
        strcmp(upper, "MERGED") != 0) {
        return ST_BAD_ARG;
    }
    if (length + 1 > out_size) {
        return ST_BAD_ARG;
    }
    memcpy(out, upper, length + 1);
    return ST_OK;
}

StatusCode srch_filter(const Registry *registry, int64_t min_score, const char *status_filter,
                       int64_t limit, OutLines *out)
{
    Workspace ordered[REG_MAX_ITEMS];
    int total = 0;
    int kept = 0;
    reg_sorted(registry, ordered, &total);
    for (int index = 0; index < total; index++) {
        if (met_score(&ordered[index]) < min_score) {
            continue;
        }
        if (status_filter[0] != '\0' && strcmp(ordered[index].status, status_filter) != 0) {
            continue;
        }
        ordered[kept] = ordered[index];
        kept++;
    }
    qsort(ordered, (size_t)kept, sizeof(Workspace), srch_compare);
    if (limit >= 0 && limit < (int64_t)kept) {
        kept = (int)limit;
    }
    char buffer[OUT_LINE_MAX];
    out_reset(out);
    met_result(ordered, kept, buffer, sizeof(buffer));
    if (!out_push(out, buffer)) {
        return ST_RANGE;
    }
    for (int index = 0; index < kept; index++) {
        met_row(index + 1, &ordered[index], buffer, sizeof(buffer));
        if (!out_push(out, buffer)) {
            return ST_RANGE;
        }
    }
    return ST_OK;
}
