#include "app.h"

void cmd_build(State *state, char *tokens[], int count) {
    if (!arity(count, 4)) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long fid = 0;
    long long size = 0;
    int kind = parse_type(tokens[2]);
    if (!parse_int(tokens[1], 1, 9999, &fid) || kind == 0 || !parse_int(tokens[3], 1, 9, &size)) {
        printf("ERR ARG\n");
        return;
    }
    if (state->nfac >= MAX_FACILITIES) {
        printf("ERR LIMIT\n");
        return;
    }
    if (find_facility(state, fid) >= 0) {
        printf("ERR EXISTS\n");
        return;
    }
    Metrics metric = metrics_for(kind, (int)size);
    if (state->capital < metric.cost) {
        printf("ERR FUNDS\n");
        return;
    }
    history_push(state);
    state->capital -= metric.cost;
    Facility item = {kind, (int)size, (int)metric.appeal, (int)metric.capacity,
                     (int)metric.upkeep, fid, 0};
    store_facility(state, &item);
    printf("OK BUILD %lld %lld %lld\n", fid, metric.cost, state->capital);
}

void cmd_guest(State *state, char *tokens[], int count) {
    if (!arity(count, 5)) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long gid = 0;
    long long nights = 0;
    long long party = 0;
    int pref = parse_pref(tokens[4]);
    if (!parse_int(tokens[1], 1, 9999, &gid) || !parse_int(tokens[2], 1, 30, &nights) ||
        !parse_int(tokens[3], 1, 20, &party) || pref == 0) {
        printf("ERR ARG\n");
        return;
    }
    if (state->nguest >= MAX_GUESTS) {
        printf("ERR LIMIT\n");
        return;
    }
    if (find_guest(state, gid) >= 0) {
        printf("ERR EXISTS\n");
        return;
    }
    long long fee = party * 50;
    if (state->capital < fee) {
        printf("ERR FUNDS\n");
        return;
    }
    history_push(state);
    state->capital -= fee;
    Guest item = {gid, (int)party, pref, (int)nights, 0, true, 0, 0};
    store_guest(state, &item);
    printf("OK GUEST %lld %lld %lld\n", gid, fee, state->capital);
}

void cmd_step(State *state, char *tokens[], int count) {
    if (!arity(count, 2)) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long days = 0;
    if (!parse_int(tokens[1], 1, 30, &days)) {
        printf("ERR ARG\n");
        return;
    }
    history_push(state);
    long long revenue = 0;
    long long upkeep = 0;
    for (int d = 0; d < (int)days; d += 1) {
        state->day += 1;
        long long day_revenue = 0;
        long long cap = total_capacity(state);
        long long appeal = total_appeal(state);
        long long occupied = occupied_party(state);
        for (int i = 0; i < state->nguest; i += 1) {
            Guest *guest = &state->guests[i];
            if (!guest->active) {
                continue;
            }
            long long sat = satisfaction(state, guest, cap, appeal, occupied);
            long long spend = guest->party * (50 + sat / 2);
            distribute(state, guest, spend);
            guest->spent += spend;
            guest->happy_sum += sat;
            guest->stayed += 1;
            guest->nights -= 1;
            if (guest->nights <= 0) {
                guest->active = false;
            }
            state->revenue_total += spend;
            state->happy_total += sat;
            state->stayed_total += 1;
            day_revenue += spend;
        }
        long long pay = total_upkeep(state);
        state->upkeep_total += pay;
        state->capital += day_revenue - pay;
        revenue += day_revenue;
        upkeep += pay;
    }
    printf("OK STEP %lld %lld %lld %lld %lld %d\n", days, revenue, upkeep,
           revenue - upkeep, state->capital, active_count(state));
}
