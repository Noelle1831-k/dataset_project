#include "app.h"

void missionInit(Mission *m, int tiles, int energy) {
    m->tiles = tiles;
    m->max_energy = energy;
    m->energy = energy;
    m->pos = 0;
    m->noise = 0;
    m->combo = 0;
    m->kills = 0;
    m->score = 0;
    m->targets = NULL;
    m->count = 0;
    m->cap = 0;
}

void missionFree(Mission *m) {
    free(m->targets);
    m->targets = NULL;
    m->count = 0;
    m->cap = 0;
}

int findTarget(const Mission *m, const char *tid) {
    int i;
    for (i = 0; i < m->count; i += 1) {
        if (strcmp(m->targets[i].tid, tid) == 0) {
            return i;
        }
    }
    return -1;
}

int addTarget(Mission *m, const Target *t) {
    if (m->count >= m->cap) {
        int next = m->cap > 0 ? m->cap * 2 : 8;
        Target *grown = (Target *)realloc(m->targets, (size_t)next * sizeof(Target));
        if (grown == NULL) {
            return 0;
        }
        m->targets = grown;
        m->cap = next;
    }
    m->targets[m->count] = *t;
    m->count += 1;
    return 1;
}

int targetValue(const Mission *m, const Target *t) {
    return t->pri * 100 + t->armor * 2 + (m->tiles - t->pos);
}

void snapshotTake(const Mission *m, Snapshot *snap) {
    snap->energy = m->energy;
    snap->pos = m->pos;
    snap->noise = m->noise;
    snap->combo = m->combo;
    snap->kills = m->kills;
    snap->score = m->score;
    snap->count = m->count;
    snap->rows = NULL;
    if (m->count > 0) {
        snap->rows = (Target *)malloc((size_t)m->count * sizeof(Target));
        if (snap->rows != NULL) {
            memcpy(snap->rows, m->targets, (size_t)m->count * sizeof(Target));
        } else {
            snap->count = 0;
        }
    }
}

void snapshotFree(Snapshot *snap) {
    free(snap->rows);
    snap->rows = NULL;
    snap->count = 0;
}

void snapshotApply(Mission *m, const Snapshot *snap) {
    m->energy = snap->energy;
    m->pos = snap->pos;
    m->noise = snap->noise;
    m->combo = snap->combo;
    m->kills = snap->kills;
    m->score = snap->score;
    free(m->targets);
    m->targets = NULL;
    m->count = 0;
    m->cap = 0;
    if (snap->count > 0) {
        m->targets = (Target *)malloc((size_t)snap->count * sizeof(Target));
        if (m->targets != NULL) {
            memcpy(m->targets, snap->rows, (size_t)snap->count * sizeof(Target));
            m->count = snap->count;
            m->cap = snap->count;
        }
    }
}
