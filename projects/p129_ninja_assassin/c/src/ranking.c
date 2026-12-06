#include "app.h"

typedef struct {
    int value;
    int pos;
    char tid[MAX_ID_LEN + 2];
} RankRow;

static int rankCmp(const void *pa, const void *pb) {
    const RankRow *a = (const RankRow *)pa;
    const RankRow *b = (const RankRow *)pb;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    if (a->pos != b->pos) {
        return a->pos < b->pos ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

static int buildRanked(const Mission *m, RankRow **outRows) {
    int count = 0;
    int i;
    RankRow *rows = NULL;
    if (m->count > 0) {
        rows = (RankRow *)malloc((size_t)m->count * sizeof(RankRow));
        if (rows == NULL) {
            *outRows = NULL;
            return 0;
        }
    }
    for (i = 0; i < m->count; i += 1) {
        if (m->targets[i].alive) {
            rows[count].value = targetValue(m, &m->targets[i]);
            rows[count].pos = m->targets[i].pos;
            snprintf(rows[count].tid, sizeof(rows[count].tid), "%s", m->targets[i].tid);
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(RankRow), rankCmp);
    *outRows = rows;
    return count;
}

int rankLines(const Mission *m, int limit) {
    RankRow *rows = NULL;
    int count = buildRanked(m, &rows);
    int shown = count;
    int slot = 0;
    if (limit < shown) {
        shown = limit;
    }
    printf("count=%d\n", shown);
    while (slot < shown) {
        printf("R %d %s %d\n", slot + 1, rows[slot].tid, rows[slot].value);
        slot += 1;
    }
    free(rows);
    return 1;
}

void rankSummary(const Mission *m, char *buf, int size) {
    RankRow *rows = NULL;
    int count = buildRanked(m, &rows);
    if (count == 0) {
        snprintf(buf, (size_t)size, "OK BEST none remain=%d", count);
    } else {
        snprintf(buf, (size_t)size, "OK BEST id=%s value=%d remain=%d",
                 rows[0].tid, rows[0].value, count);
    }
    free(rows);
}
