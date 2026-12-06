#include "app.h"

static int compare_rows(const void *a, const void *b) {
    const Row *left = (const Row *)a;
    const Row *right = (const Row *)b;
    if (left->score != right->score) {
        return right->score - left->score;
    }
    return strcmp(left->sid, right->sid);
}

static int collect_rows(const Store *s, int hour, Row *rows) {
    Segment *all[MAX_SEGMENTS];
    int total = store_all(s, all);
    int i = 0;
    while (i < total) {
        rows[i].score = predict_score(all[i], hour);
        snprintf(rows[i].sid, MAX_ID + 1, "%s", all[i]->sid);
        i += 1;
    }
    qsort(rows, (size_t)total, sizeof(Row), compare_rows);
    return total;
}

static int take_top(const Store *s, int k, int hour, Row *rows) {
    int total = collect_rows(s, hour, rows);
    if (k < total) {
        return k;
    }
    return total;
}

int format_rank(const Store *s, int k, int hour, char lines[][MAX_LINE],
                int max_lines) {
    Row rows[MAX_SEGMENTS];
    int total = take_top(s, k, hour, rows);
    if (total == 0) {
        snprintf(lines[0], MAX_LINE, "RANK EMPTY");
        return 1;
    }
    int produced = 0;
    int i = 0;
    while (i < total && produced < max_lines) {
        snprintf(lines[produced], MAX_LINE, "RANK %d %s %d", i + 1, rows[i].sid,
                 rows[i].score);
        produced += 1;
        i += 1;
    }
    return produced;
}
