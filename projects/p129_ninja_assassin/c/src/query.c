#include "app.h"

static int corridorCmp(const void *pa, const void *pb) {
    const Target *a = (const Target *)pa;
    const Target *b = (const Target *)pb;
    if (a->pos != b->pos) {
        return a->pos < b->pos ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

static int idCmp(const void *pa, const void *pb) {
    const Target *a = (const Target *)pa;
    const Target *b = (const Target *)pb;
    return strcmp(a->tid, b->tid);
}

static int inReach(const Mission *m, const Target *t) {
    int dist = m->pos - t->pos;
    if (dist < 0) {
        dist = -dist;
    }
    return dist <= MAX_REACH;
}

static void printRows(const Mission *m, const Target *rows, int count) {
    int i;
    printf("count=%d\n", count);
    for (i = 0; i < count; i += 1) {
        printf("T %s %d %d %d %d\n", rows[i].tid, rows[i].pos, rows[i].pri,
               rows[i].armor, targetValue(m, &rows[i]));
    }
}

static void queryTargets(const Mission *m) {
    int count = 0;
    int i;
    Target *rows = NULL;
    if (m->count > 0) {
        rows = (Target *)malloc((size_t)m->count * sizeof(Target));
        if (rows == NULL) {
            printf("count=0\n");
            return;
        }
    }
    for (i = 0; i < m->count; i += 1) {
        if (m->targets[i].alive) {
            rows[count] = m->targets[i];
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Target), corridorCmp);
    printRows(m, rows, count);
    free(rows);
}

static void queryReach(const Mission *m) {
    int count = 0;
    int i;
    Target *rows = NULL;
    if (m->count > 0) {
        rows = (Target *)malloc((size_t)m->count * sizeof(Target));
        if (rows == NULL) {
            printf("count=0\n");
            return;
        }
    }
    for (i = 0; i < m->count; i += 1) {
        if (m->targets[i].alive && inReach(m, &m->targets[i])) {
            rows[count] = m->targets[i];
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Target), corridorCmp);
    printRows(m, rows, count);
    free(rows);
}

static void queryDead(const Mission *m) {
    int count = 0;
    int i;
    Target *rows = NULL;
    if (m->count > 0) {
        rows = (Target *)malloc((size_t)m->count * sizeof(Target));
        if (rows == NULL) {
            printf("count=0\n");
            return;
        }
    }
    for (i = 0; i < m->count; i += 1) {
        if (!m->targets[i].alive) {
            rows[count] = m->targets[i];
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(Target), idCmp);
    printRows(m, rows, count);
    free(rows);
}

int dispatchQuery(const Mission *m, const char *sub) {
    if (strcmp(sub, "targets") == 0) {
        queryTargets(m);
        return 1;
    }
    if (strcmp(sub, "reach") == 0) {
        queryReach(m);
        return 1;
    }
    if (strcmp(sub, "dead") == 0) {
        queryDead(m);
        return 1;
    }
    if (strcmp(sub, "pos") == 0) {
        printf("pos=%d\n", m->pos);
        return 1;
    }
    if (strcmp(sub, "tiles") == 0) {
        printf("tiles=%d\n", m->tiles);
        return 1;
    }
    return 0;
}
