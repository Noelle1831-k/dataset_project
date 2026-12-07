#include "common.h"

static const char *const REPORT_KEYS[] = {"group"};

static int64_t mean_value(int64_t total, int count) {
    return total / (int64_t)count;
}

static int cmp_int64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static int64_t median_sorted(const int64_t *scores, int count) {
    int middle = count / 2;
    if (count % 2 == 1) {
        return scores[middle];
    }
    return (scores[middle - 1] + scores[middle]) / 2;
}

static int64_t p90_sorted(const int64_t *scores, int count) {
    int rank = (90 * count + 99) / 100 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= count) {
        rank = count - 1;
    }
    return scores[rank];
}

StatusCode met_render_search(const CultureItem *rows, int shown, int matched,
                             char lines[][LINE_CAP], int line_capacity, int *line_count) {
    if (line_capacity < 1) {
        return ST_EMPTY;
    }
    snprintf(lines[0], LINE_CAP, "SEARCH matched=%d shown=%d", matched, shown);
    int count = 1;
    for (int index = 0; index < shown && count < line_capacity; index++) {
        dom_format_item(&rows[index], lines[count], LINE_CAP);
        count++;
    }
    *line_count = count;
    return ST_OK;
}

StatusCode met_report(const Registry *registry, const FieldMap *fields,
                      char lines[][LINE_CAP], int line_capacity, int *line_count) {
    if (!lex_check_keys(fields, REPORT_KEYS, 1)) {
        return ST_BAD_ARG;
    }
    const char *group = lex_get(fields, "group");
    if (group == NULL) {
        group = "region";
    }
    if (strcmp(group, "region") != 0 && strcmp(group, "medium") != 0) {
        return ST_BAD_ARG;
    }
    char keys[MAX_GROUPS][17];
    int key_count = 0;
    int alerts = 0;
    for (int index = 0; index < reg_count(registry); index++) {
        const CultureItem *item = reg_at(registry, index);
        if (item->score >= 9000) {
            alerts++;
        }
        const char *key = strcmp(group, "region") == 0 ? item->region : item->medium;
        bool present = false;
        for (int scan = 0; scan < key_count; scan++) {
            if (strcmp(keys[scan], key) == 0) {
                present = true;
                break;
            }
        }
        if (!present && key_count < MAX_GROUPS) {
            strcpy(keys[key_count], key);
            key_count++;
        }
    }
    for (int left = 0; left < key_count; left++) {
        for (int right = left + 1; right < key_count; right++) {
            if (strcmp(keys[left], keys[right]) > 0) {
                char swap[17];
                strcpy(swap, keys[left]);
                strcpy(keys[left], keys[right]);
                strcpy(keys[right], swap);
            }
        }
    }
    if (line_capacity < key_count + 1) {
        return ST_EMPTY;
    }
    snprintf(lines[0], LINE_CAP, "REPORT group=%s groups=%d alerts=%d",
             group, key_count, alerts);
    int count = 1;
    int64_t scores[MAX_ITEMS];
    for (int key_index = 0; key_index < key_count; key_index++) {
        int score_count = 0;
        int64_t total = 0;
        const CultureItem *top = NULL;
        for (int index = 0; index < reg_count(registry); index++) {
            const CultureItem *item = reg_at(registry, index);
            const char *key = strcmp(group, "region") == 0 ? item->region : item->medium;
            if (strcmp(key, keys[key_index]) != 0) {
                continue;
            }
            scores[score_count++] = item->score;
            total += item->score;
            if (top == NULL || item->score > top->score ||
                (item->score == top->score && strcmp(item->ident, top->ident) < 0)) {
                top = item;
            }
        }
        qsort(scores, (size_t)score_count, sizeof(int64_t), cmp_int64);
        snprintf(lines[count], LINE_CAP,
                 "GROUP key=%s count=%d mean=%" PRId64 " median=%" PRId64
                 " p90=%" PRId64 " top=%s",
                 keys[key_index], score_count, mean_value(total, score_count),
                 median_sorted(scores, score_count), p90_sorted(scores, score_count),
                 top->ident);
        count++;
    }
    *line_count = count;
    return ST_OK;
}
