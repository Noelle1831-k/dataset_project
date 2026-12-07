#include "common.h"

static int met_cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    return a > b ? 1 : 0;
}

static size_t met_teams_of(const Registry *reg, const char *eid) {
    size_t count = 0;
    for (size_t index = 0; index < reg->n_teams; index += 1) {
        if (strcmp(reg->teams[index].event, eid) == 0) {
            count += 1;
        }
    }
    return count;
}

static size_t met_refs_of(const Registry *reg, const char *eid) {
    size_t count = 0;
    for (size_t index = 0; index < reg->n_refs; index += 1) {
        if (strcmp(reg->refs[index].event, eid) == 0) {
            count += 1;
        }
    }
    return count;
}

static size_t met_fixtures_of(const Registry *reg, const char *eid) {
    size_t count = 0;
    for (size_t index = 0; index < reg->n_fixtures; index += 1) {
        if (strcmp(reg->fixtures[index].event, eid) == 0) {
            count += 1;
        }
    }
    return count;
}

int64_t met_mean_bp(int64_t total, int64_t count) {
    if (count == 0) {
        return 0;
    }
    return (total * 10000) / count;
}

int64_t met_lower_median(const int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    return values[(count - 1) / 2];
}

void met_event_line(const Registry *reg, const DomEvent *ev, char out[OPS_LINE_BUF]) {
    char status[DOM_STATUS_BUF];
    dom_event_status((int64_t)met_teams_of(reg, ev->eid), ev->capacity,
                     reg_final_count(reg, ev->eid), status);
    snprintf(out, OPS_LINE_BUF,
             "OK REPORT kind=event id=%s sport=%s capacity=%" PRId64 " fee=%" PRId64
             " teams=%zu refs=%zu fixtures=%zu final=%" PRId64 " goals=%" PRId64
             " status=%s",
             ev->eid, ev->sport, ev->capacity, ev->fee,
             met_teams_of(reg, ev->eid), met_refs_of(reg, ev->eid),
             met_fixtures_of(reg, ev->eid), reg_final_count(reg, ev->eid),
             reg_goals_of(reg, ev->eid), status);
}

void met_stats_line(const Registry *reg, char out[OPS_LINE_BUF]) {
    int64_t totals[MAX_TOTAL_FIXTURES];
    size_t count = 0;
    int64_t goals = 0;
    for (size_t index = 0; index < reg->n_fixtures; index += 1) {
        if (strcmp(reg->fixtures[index].status, "FINAL") == 0) {
            totals[count] = reg->fixtures[index].home_score +
                            reg->fixtures[index].away_score;
            count += 1;
        }
    }
    qsort(totals, count, sizeof(totals[0]), met_cmp_i64);
    for (size_t index = 0; index < count; index += 1) {
        goals += totals[index];
    }
    snprintf(out, OPS_LINE_BUF,
             "OK REPORT kind=stats events=%zu teams=%zu refs=%zu fixtures=%zu"
             " final=%zu goals=%" PRId64 " mean_bp=%" PRId64 " median=%" PRId64
             " max=%" PRId64 " min=%" PRId64,
             reg->n_events, reg->n_teams, reg->n_refs, reg->n_fixtures,
             count, goals, met_mean_bp(goals, (int64_t)count),
             met_lower_median(totals, count),
             count > 0 ? totals[count - 1] : 0,
             count > 0 ? totals[0] : 0);
}

size_t met_table_lines(const Registry *reg, const DomEvent *ev,
                       char out[][OPS_LINE_BUF], size_t cap) {
    TeamList rows;
    size_t used = 0;
    srch_standings(reg, ev->eid, &rows);
    if (used < cap) {
        snprintf(out[used], OPS_LINE_BUF, "OK REPORT kind=table event=%s rows=%zu",
                 ev->eid, rows.count);
        used += 1;
    }
    for (size_t index = 0; index < rows.count && used < cap; index += 1) {
        const DomTeam *tm = rows.items[index];
        snprintf(out[used], OPS_LINE_BUF,
                 "ROW pos=%zu team=%s seed=%" PRId64 " played=%" PRId64
                 " w=%" PRId64 " d=%" PRId64 " l=%" PRId64 " gf=%" PRId64
                 " ga=%" PRId64 " gd=%" PRId64 " points=%" PRId64,
                 index + 1, tm->tid, tm->seed, tm->played, tm->wins, tm->draws,
                 tm->losses, tm->goals_for, tm->goals_against,
                 tm->goals_for - tm->goals_against, tm->points);
        used += 1;
    }
    return used;
}

size_t met_filter_lines(const Registry *reg, const char *sport, const char *status,
                        char out[][OPS_LINE_BUF], size_t cap) {
    EventList events;
    size_t used = 0;
    srch_filter(reg, sport, status, &events);
    if (used < cap) {
        snprintf(out[used], OPS_LINE_BUF, "OK REPORT kind=filter n=%zu", events.count);
        used += 1;
    }
    for (size_t index = 0; index < events.count && used < cap; index += 1) {
        const DomEvent *ev = events.items[index].event;
        snprintf(out[used], OPS_LINE_BUF,
                 "EV id=%s sport=%s status=%s teams=%zu fixtures=%zu",
                 ev->eid, ev->sport, events.items[index].status,
                 met_teams_of(reg, ev->eid), met_fixtures_of(reg, ev->eid));
        used += 1;
    }
    return used;
}

size_t met_top_lines(const Registry *reg, const DomEvent *ev, int64_t k,
                     char out[][OPS_LINE_BUF], size_t cap) {
    TeamList rows;
    size_t used = 0;
    srch_top(reg, ev->eid, k, &rows);
    if (used < cap) {
        snprintf(out[used], OPS_LINE_BUF, "OK REPORT kind=top event=%s n=%zu",
                 ev->eid, rows.count);
        used += 1;
    }
    for (size_t index = 0; index < rows.count && used < cap; index += 1) {
        const DomTeam *tm = rows.items[index];
        snprintf(out[used], OPS_LINE_BUF,
                 "RANK r=%zu team=%s goals=%" PRId64 " points=%" PRId64,
                 index + 1, tm->tid, tm->goals_for, tm->points);
        used += 1;
    }
    return used;
}
