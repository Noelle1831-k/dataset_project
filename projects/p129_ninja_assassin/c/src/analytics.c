#include "app.h"

int sumValue(const Mission *m) {
    int total = 0;
    int i;
    for (i = 0; i < m->count; i += 1) {
        if (m->targets[i].alive) {
            total += targetValue(m, &m->targets[i]);
        }
    }
    return total;
}

int sumArmor(const Mission *m) {
    int total = 0;
    int i;
    for (i = 0; i < m->count; i += 1) {
        if (m->targets[i].alive) {
            total += m->targets[i].armor;
        }
    }
    return total;
}

int meanValue(const Mission *m, int count) {
    if (count <= 0) {
        return 0;
    }
    return sumValue(m) / count;
}

static int intCmp(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int medianPri(const Mission *m, int count) {
    int i;
    int slot = 0;
    int *pris;
    int result;
    if (count <= 0) {
        return 0;
    }
    pris = (int *)malloc((size_t)count * sizeof(int));
    if (pris == NULL) {
        return 0;
    }
    for (i = 0; i < m->count; i += 1) {
        if (m->targets[i].alive) {
            pris[slot] = m->targets[i].pri;
            slot += 1;
        }
    }
    qsort(pris, (size_t)count, sizeof(int), intCmp);
    result = pris[(count - 1) / 2];
    free(pris);
    return result;
}

void statsLine(const Mission *m, char *buf, int size) {
    int count = 0;
    int dead = 0;
    int i;
    for (i = 0; i < m->count; i += 1) {
        if (m->targets[i].alive) {
            count += 1;
        } else {
            dead += 1;
        }
    }
    snprintf(buf, (size_t)size,
             "OK STATS tiles=%d pos=%d energy=%d noise=%d alive=%d dead=%d kills=%d combo=%d score=%d avg=%d median=%d armor=%d",
             m->tiles, m->pos, m->energy, m->noise, count, dead, m->kills,
             m->combo, m->score, meanValue(m, count), medianPri(m, count), sumArmor(m));
}

void stateLine(const Mission *m, char *buf, int size) {
    int count = 0;
    int dead = 0;
    int i;
    for (i = 0; i < m->count; i += 1) {
        if (m->targets[i].alive) {
            count += 1;
        } else {
            dead += 1;
        }
    }
    snprintf(buf, (size_t)size,
             "OK STATE tiles=%d pos=%d energy=%d noise=%d combo=%d kills=%d score=%d alive=%d dead=%d",
             m->tiles, m->pos, m->energy, m->noise, m->combo, m->kills,
             m->score, count, dead);
}
