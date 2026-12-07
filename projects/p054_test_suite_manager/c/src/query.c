#include "app.h"

static int compare_priority(const void *left, const void *right) {
    const CaseItem *a = (const CaseItem *)left;
    const CaseItem *b = (const CaseItem *)right;
    if (a->priority != b->priority) {
        if (a->priority > b->priority) {
            return -1;
        }
        return 1;
    }
    if (a->duration != b->duration) {
        return a->duration < b->duration ? -1 : 1;
    }
    return strcmp(a->cid, b->cid);
}

int matches(const CaseItem *item, const char *sid, int min_priority) {
    if (strcmp(item->suite, sid) != 0) {
        return 0;
    }
    if (item->priority < min_priority) {
        return 0;
    }
    return 1;
}

void sort_by_priority(CaseItem *items, int count) {
    if (count < 2) {
        return;
    }
    qsort(items, (size_t)count, sizeof(CaseItem), compare_priority);
}

void cmd_query(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    CaseItem rows[MAX_CASES];
    int found = 0;
    int idx = 0;
    (void)hist;
    if (count != 2) {
        printf("ERR ARG\n");
        return;
    }
    if (!valid_id(tokens[1])) {
        printf("ERR ARG\n");
        return;
    }
    if (find_suite(st, tokens[1]) < 0) {
        printf("ERR NO_SUITE\n");
        return;
    }
    for (idx = 0; idx < st->case_count; ++idx) {
        const CaseItem *item = &st->cases[idx];
        if (!matches(item, tokens[1], 1)) {
            continue;
        }
        if (item->duration <= 0) {
            continue;
        }
        rows[found] = *item;
        found += 1;
    }
    sort_by_priority(rows, found);
    printf("QUERY %s %d\n", tokens[1], found);
    for (idx = 0; idx < found; ++idx) {
        printf("C %s %d %d %lld\n", rows[idx].cid, rows[idx].priority, rows[idx].duration,
               score_of(&rows[idx]));
    }
}
