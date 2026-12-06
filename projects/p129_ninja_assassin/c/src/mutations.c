#include "app.h"

static MutResult failResult(const char *code) {
    MutResult res;
    res.ok = 0;
    snprintf(res.err, sizeof(res.err), "%s", code);
    res.line[0] = '\0';
    return res;
}

MutResult spawnTarget(Mission *m, const char *tid, int pos, int pri, int armor) {
    MutResult res;
    Target t;
    if (findTarget(m, tid) >= 0) {
        return failResult("ERR DUP_ID");
    }
    if (pos < 0 || pos > m->tiles) {
        return failResult("ERR BOUNDS");
    }
    if (pri < 1 || pri > MAX_PRI || armor < 0 || armor > MAX_ARMOR) {
        return failResult("ERR RANGE");
    }
    t.tid[0] = '\0';
    snprintf(t.tid, sizeof(t.tid), "%s", tid);
    t.pos = pos;
    t.pri = pri;
    t.armor = armor;
    t.alive = 1;
    if (!addTarget(m, &t)) {
        return failResult("ERR NOMEM");
    }
    res.ok = 1;
    res.err[0] = '\0';
    snprintf(res.line, sizeof(res.line),
             "OK SPAWN id=%s pos=%d pri=%d armor=%d total=%d",
             tid, pos, pri, armor, m->count);
    return res;
}

MutResult advanceMission(Mission *m, int steps, int silent) {
    MutResult res;
    int dist;
    int targetPos;
    int cost;
    if (steps == 0) {
        return failResult("ERR RANGE");
    }
    dist = steps > 0 ? steps : -steps;
    targetPos = m->pos + steps;
    if (targetPos < 0 || targetPos > m->tiles) {
        return failResult("ERR BOUNDS");
    }
    cost = silent ? dist * 2 : dist;
    if (cost > m->energy) {
        return failResult("ERR NO_ENERGY");
    }
    m->energy -= cost;
    m->pos = targetPos;
    if (silent) {
        m->combo += 1;
    } else {
        m->noise += dist;
        m->combo = 0;
    }
    res.ok = 1;
    res.err[0] = '\0';
    snprintf(res.line, sizeof(res.line), "OK %s pos=%d energy=%d noise=%d",
             silent ? "SNEAK" : "MOVE", m->pos, m->energy, m->noise);
    return res;
}

MutResult strikeTarget(Mission *m, const char *tid) {
    MutResult res;
    int slot = findTarget(m, tid);
    int dist;
    int cost;
    int gained;
    Target *t;
    if (slot < 0) {
        return failResult("ERR NO_TARGET");
    }
    t = &m->targets[slot];
    if (!t->alive) {
        return failResult("ERR DEAD");
    }
    dist = m->pos - t->pos;
    if (dist < 0) {
        dist = -dist;
    }
    if (dist > MAX_REACH) {
        return failResult("ERR OUT_OF_REACH");
    }
    cost = 1 + t->armor / 10;
    if (cost > m->energy) {
        return failResult("ERR NO_ENERGY");
    }
    m->energy -= cost;
    m->noise += t->pri;
    m->combo += 1;
    t->alive = 0;
    m->kills += 1;
    gained = targetValue(m, t) + m->combo * 10;
    m->score += gained;
    res.ok = 1;
    res.err[0] = '\0';
    snprintf(res.line, sizeof(res.line),
             "OK STRIKE id=%s score=%d combo=%d total=%d energy=%d noise=%d",
             tid, gained, m->combo, m->score, m->energy, m->noise);
    return res;
}
