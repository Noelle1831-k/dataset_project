#include "app.h"

static int compare_rows(const void *left, const void *right) {
    const QueryRow *first = (const QueryRow *)left;
    const QueryRow *second = (const QueryRow *)right;
    if (first->best != second->best) {
        if (first->best > second->best) {
            return -1;
        }
        return 1;
    }
    return strcmp(first->id, second->id);
}

void ranking_print_top(Session *session, int limit, long long min_score) {
    QueryRow rows[MAX_CARS];
    int count = query_collect(session, min_score, rows, MAX_CARS);
    qsort(rows, (size_t)count, sizeof(QueryRow), compare_rows);
    int visible = count;
    if (visible > limit) {
        visible = limit;
    }
    printf("TOP %d\n", visible);
    int index = 0;
    while (index < visible) {
        printf("%s %lld %d\n", rows[index].id, rows[index].best, rows[index].count);
        index += 1;
    }
}
