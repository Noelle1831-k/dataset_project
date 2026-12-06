#include "app.h"

typedef struct {
    int util;
    int load;
    int active;
    int id;
    int cap;
    char name[MAX_NAME_LEN + 1];
} RankRow;

static int row_before(const RankRow *left, const RankRow *right) {
    if (left->util != right->util) {
        return left->util > right->util;
    }
    if (left->load != right->load) {
        return left->load > right->load;
    }
    return left->id < right->id;
}

static void sort_rows(RankRow *rows, int n) {
    int i = 0;
    int j = 0;
    for (i = 1; i < n; i += 1) {
        RankRow key = rows[i];
        j = i - 1;
        while (j >= 0 && !row_before(&rows[j], &key)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

void rank_emps(Store *st, int k) {
    RankRow rows[MAX_EMPS];
    int n = 0;
    int i = 0;
    for (i = 0; i < st->emp_count; i += 1) {
        Employee *emp = &st->emps[i];
        RankRow row;
        row.id = emp->id;
        row.cap = emp->cap;
        copy_text(row.name, sizeof(row.name), emp->name);
        row.load = emp_load(st, emp->id);
        row.active = emp_active_count(st, emp->id);
        row.util = util_bp(row.load, emp->cap);
        rows[n] = row;
        n += 1;
    }
    sort_rows(rows, n);
    printf("RANK %d of %d\n", k, st->emp_count);
    for (i = 0; i < n && i < k; i += 1) {
        printf("R %d E%d %s util=%d load=%d/%d active=%d\n", i + 1, rows[i].id,
               rows[i].name, rows[i].util, rows[i].load, rows[i].cap, rows[i].active);
    }
}
