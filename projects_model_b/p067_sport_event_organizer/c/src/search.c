#include "common.h"

static int srch_cmp_standings(const void *left, const void *right) {
    const DomTeam *a = *(const DomTeam *const *)left;
    const DomTeam *b = *(const DomTeam *const *)right;
    int64_t diff_a = a->goals_for - a->goals_against;
    int64_t diff_b = b->goals_for - b->goals_against;
    if (a->points != b->points) {
        return a->points > b->points ? -1 : 1;
    }
    if (diff_a != diff_b) {
        return diff_a > diff_b ? -1 : 1;
    }
    if (a->goals_for != b->goals_for) {
        return a->goals_for > b->goals_for ? -1 : 1;
    }
    if (a->seed != b->seed) {
        return a->seed < b->seed ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

static int srch_cmp_top(const void *left, const void *right) {
    const DomTeam *a = *(const DomTeam *const *)left;
    const DomTeam *b = *(const DomTeam *const *)right;
    if (a->goals_for != b->goals_for) {
        return a->goals_for > b->goals_for ? -1 : 1;
    }
    if (a->points != b->points) {
        return a->points > b->points ? -1 : 1;
    }
    if (a->seed != b->seed) {
        return a->seed < b->seed ? -1 : 1;
    }
    return strcmp(a->tid, b->tid);
}

static int srch_cmp_event(const void *left, const void *right) {
    const EventHit *a = (const EventHit *)left;
    const EventHit *b = (const EventHit *)right;
    return strcmp(a->event->eid, b->event->eid);
}

static size_t srch_roster(const Registry *reg, const char *eid) {
    size_t count = 0;
    for (size_t index = 0; index < reg->n_teams; index += 1) {
        if (strcmp(reg->teams[index].event, eid) == 0) {
            count += 1;
        }
    }
    return count;
}

void srch_standings(const Registry *reg, const char *eid, TeamList *out) {
    out->count = 0;
    for (size_t index = 0; index < reg->n_teams; index += 1) {
        if (strcmp(reg->teams[index].event, eid) == 0 &&
            out->count < MAX_TEAMS_PER_EVENT) {
            out->items[out->count] = &reg->teams[index];
            out->count += 1;
        }
    }
    qsort(out->items, out->count, sizeof(out->items[0]), srch_cmp_standings);
}

void srch_top(const Registry *reg, const char *eid, int64_t k, TeamList *out) {
    srch_standings(reg, eid, out);
    qsort(out->items, out->count, sizeof(out->items[0]), srch_cmp_top);
    if (k >= 0 && (size_t)k < out->count) {
        out->count = (size_t)k;
    }
}

void srch_filter(const Registry *reg, const char *sport, const char *status,
                 EventList *out) {
    out->count = 0;
    for (size_t index = 0; index < reg->n_events; index += 1) {
        const DomEvent *ev = &reg->events[index];
        char state[DOM_STATUS_BUF];
        dom_event_status((int64_t)srch_roster(reg, ev->eid), ev->capacity,
                         reg_final_count(reg, ev->eid), state);
        if (sport != NULL && strcmp(ev->sport, sport) != 0) {
            continue;
        }
        if (status != NULL && strcmp(state, status) != 0) {
            continue;
        }
        out->items[out->count].event = ev;
        snprintf(out->items[out->count].status, DOM_STATUS_BUF, "%s", state);
        out->count += 1;
    }
    qsort(out->items, out->count, sizeof(out->items[0]), srch_cmp_event);
}
