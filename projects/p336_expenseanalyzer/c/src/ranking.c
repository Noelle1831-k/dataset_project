#include "app.h"

static int compare_expense_rank(const void *left, const void *right) {
    const Entry *a = *(const Entry **)left;
    const Entry *b = *(const Entry **)right;
    if (a->amount != b->amount) {
        return b->amount - a->amount;
    }
    return a->eid - b->eid;
}

void ranking_top(Store *st, int k) {
    if (st->rows.count == 0 || k <= 0) {
        printf("END 0\n");
        return;
    }
    Entry **rows = (Entry **)malloc((size_t)st->rows.count * sizeof(Entry *));
    if (rows == NULL) {
        printf("END 0\n");
        return;
    }
    int used = 0;
    for (int i = 0; i < st->rows.count; i += 1) {
        if (strcmp(st->rows.items[i].kind, "exp") == 0) {
            rows[used] = &st->rows.items[i];
            used += 1;
        }
    }
    qsort(rows, (size_t)used, sizeof(Entry *), compare_expense_rank);
    int printed = 0;
    int index = 0;
    while (index < used && printed < k) {
        Entry *item = rows[index];
        printed += 1;
        printf("T %d %d %s %d\n", printed, item->eid, item->category, item->amount);
        index += 1;
    }
    printf("END %d\n", printed);
    free(rows);
}

void ranking_best_category(const Store *st, char *name, int name_cap, int *total) {
    int cap = st->rows.count > 0 ? st->rows.count : 1;
    char *names = (char *)malloc((size_t)cap * WORD_CAP);
    int *sums = (int *)malloc((size_t)cap * sizeof(int));
    int used = 0;
    if (names == NULL || sums == NULL) {
        free(names);
        free(sums);
        snprintf(name, (size_t)name_cap, "%s", "-");
        *total = 0;
        return;
    }
    for (int i = 0; i < st->rows.count; i += 1) {
        const Entry *item = &st->rows.items[i];
        if (strcmp(item->kind, "exp") != 0) {
            continue;
        }
        int slot = -1;
        for (int j = 0; j < used; j += 1) {
            if (strcmp(names + (size_t)j * WORD_CAP, item->category) == 0) {
                slot = j;
                break;
            }
        }
        if (slot < 0) {
            slot = used;
            used += 1;
            snprintf(names + (size_t)slot * WORD_CAP, WORD_CAP, "%s", item->category);
            sums[slot] = 0;
        }
        sums[slot] += item->amount;
    }
    if (used == 0) {
        snprintf(name, (size_t)name_cap, "%s", "-");
        *total = 0;
        free(names);
        free(sums);
        return;
    }
    int best = 0;
    for (int i = 1; i < used; i += 1) {
        if (sums[i] > sums[best]) {
            best = i;
        } else if (sums[i] == sums[best] && strcmp(names + (size_t)i * WORD_CAP, names + (size_t)best * WORD_CAP) < 0) {
            best = i;
        }
    }
    snprintf(name, (size_t)name_cap, "%s", names + (size_t)best * WORD_CAP);
    *total = sums[best];
    free(names);
    free(sums);
}
