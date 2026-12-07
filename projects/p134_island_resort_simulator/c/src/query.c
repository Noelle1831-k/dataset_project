#include "app.h"

void report_facility(const State *state, long long fid) {
    int idx = find_facility(state, fid);
    if (idx < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    const Facility *f = &state->facilities[idx];
    printf("FAC %lld %s %d %d %d %lld %d\n", f->fid, type_name(f->kind), f->size,
           f->appeal, f->capacity, f->income, f->upkeep);
}

void report_guest(const State *state, long long gid) {
    int idx = find_guest(state, gid);
    if (idx < 0) {
        printf("ERR NOTFOUND\n");
        return;
    }
    const Guest *g = &state->guests[idx];
    long long avg = average(g->happy_sum, g->stayed);
    printf("GUEST %lld %d %s %d %d %d %lld %lld\n", g->gid, g->party,
           (g->pref == PREF_ANY) ? "ANY" : type_name(g->pref), g->nights,
           g->stayed, g->active ? 1 : 0, g->spent, avg);
}

void report_stats(const State *state) {
    long long cap = total_capacity(state);
    long long appeal = total_appeal(state);
    int act = active_count(state);
    long long occupied = occupied_party(state);
    long long net = state->revenue_total - state->upkeep_total;
    long long avg = average(state->happy_total, state->stayed_total);
    printf("STATS %d %lld %d %lld %lld %d %lld %lld %lld %lld %lld\n", state->day,
           state->capital, state->nfac, cap, appeal, act, occupied,
           state->revenue_total, state->upkeep_total, net, avg);
}

void cmd_report(State *state, char *tokens[], int count) {
    if (count < 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (strcmp(tokens[1], "STATS") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
        } else {
            report_stats(state);
        }
        return;
    }
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long value = 0;
    if (strcmp(tokens[1], "FAC") == 0) {
        if (!parse_int(tokens[2], 1, 9999, &value)) {
            printf("ERR ARG\n");
        } else {
            report_facility(state, value);
        }
    } else if (strcmp(tokens[1], "GUEST") == 0) {
        if (!parse_int(tokens[2], 1, 9999, &value)) {
            printf("ERR ARG\n");
        } else {
            report_guest(state, value);
        }
    } else {
        printf("ERR SYNTAX\n");
    }
}
