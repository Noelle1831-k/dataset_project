#include "common.h"

static bool matches(const Territory *entity, const LeaderFilter *filter) {
    if (filter->has_region && strcmp(entity->region, filter->region) != 0) return false;
    if (filter->has_segment && strcmp(entity->segment, filter->segment) != 0) return false;
    if (filter->has_product && strcmp(entity->product, filter->product) != 0) return false;
    if (filter->has_min_score && dom_score(entity) < filter->min_score) return false;
    return true;
}

static int compare_ranked(const void *left_ptr, const void *right_ptr) {
    const Territory *left = (const Territory *)left_ptr;
    const Territory *right = (const Territory *)right_ptr;
    int64_t left_score = dom_score(left);
    int64_t right_score = dom_score(right);
    if (left_score != right_score) return left_score > right_score ? -1 : 1;
    int64_t left_att = dom_attainment(left);
    int64_t right_att = dom_attainment(right);
    if (left_att != right_att) return left_att > right_att ? -1 : 1;
    if (left->revenue != right->revenue) return left->revenue > right->revenue ? -1 : 1;
    return strcmp(left->id, right->id);
}

static StatusCode append_text(char *out, size_t cap, size_t *used, const char *text) {
    size_t length = strlen(text);
    if (*used + length + 1 > cap) return ST_BAD_ARG;
    memcpy(out + *used, text, length + 1);
    *used += length;
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, const LeaderFilter *filter,
                            int64_t limit, char *out, size_t cap) {
    Territory *rows = NULL;
    int matched = 0;
    if (registry->count > 0) {
        rows = malloc(sizeof(Territory) * (size_t)registry->count);
        if (rows == NULL) return ST_BAD_ARG;
    }
    for (int index = 0; index < registry->count; index++) {
        if (matches(&registry->items[index], filter)) {
            rows[matched++] = registry->items[index];
        }
    }
    if (matched == 0) {
        free(rows);
        return ST_EMPTY;
    }
    qsort(rows, (size_t)matched, sizeof(Territory), compare_ranked);
    int shown = matched;
    if (limit >= 0 && limit < shown) shown = (int)limit;
    char header[64];
    snprintf(header, sizeof(header), "OK LEADERBOARD N=%d", shown);
    size_t used = 0;
    StatusCode status = append_text(out, cap, &used, header);
    for (int index = 0; status == ST_OK && index < shown; index++) {
        char line[192];
        snprintf(line, sizeof(line),
                 "\nRANK=%d ID=%s SCORE=%" PRId64 " ATTAINMENT_BPS=%" PRId64
                 " REVENUE=%" PRId64 " CUSTOMERS=%" PRId64 " SHARE=%" PRId64,
                 index + 1, rows[index].id, dom_score(&rows[index]),
                 dom_attainment(&rows[index]), rows[index].revenue,
                 rows[index].customers, rows[index].share);
        status = append_text(out, cap, &used, line);
    }
    free(rows);
    return status;
}
