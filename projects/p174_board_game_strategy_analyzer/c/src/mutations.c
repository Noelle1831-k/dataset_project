#include "app.h"

#define POWER_MAX 10000
#define FROZEN_GAMES 500

static int clamp_power(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > POWER_MAX) {
        return POWER_MAX;
    }
    return value;
}

static void snapshot_of(const Strategy *strat, Snapshot *snap) {
    snap->sid = strat->sid;
    strncpy(snap->name, strat->name, NAME_MAX);
    snap->name[NAME_MAX] = '\0';
    snap->lane = strat->lane;
    snap->power = strat->power;
    snap->games = strat->games;
    snap->wins = strat->wins;
    snap->turns = strat->turns;
}

void add_strategy(Store *store, History *history, char tokens[][TOKEN_MAX], int argc, Output *out) {
    char buf[OUT_LEN];
    if (argc != 4) {
        out_push(out, "ERR ARG");
        return;
    }
    int sid = 0;
    int lane = 0;
    int power = 0;
    if (!parse_int(tokens[0], &sid) || !parse_int(tokens[2], &lane) || !parse_int(tokens[3], &power)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!valid_name(tokens[1])) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!in_range(sid, 1, 1000000) || !in_range(lane, 0, store->lanes - 1) || !in_range(power, 0, POWER_MAX)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (store_find(store, sid) != NULL) {
        out_push(out, "ERR DUP_ID");
        return;
    }
    if (store->count >= store->capacity) {
        out_push(out, "ERR CAPACITY");
        return;
    }
    Strategy strat;
    strat.sid = sid;
    strncpy(strat.name, tokens[1], NAME_MAX);
    strat.name[NAME_MAX] = '\0';
    strat.lane = lane;
    strat.power = power;
    strat.games = 0;
    strat.wins = 0;
    strat.turns = 0;
    Snapshot snap;
    snapshot_of(&strat, &snap);
    history_push(history, 'A', &snap);
    store_insert(store, &strat);
    snprintf(buf, sizeof(buf), "OK ADD %d", sid);
    out_push(out, buf);
}

void move_strategy(Store *store, History *history, char tokens[][TOKEN_MAX], int argc, Output *out) {
    char buf[OUT_LEN];
    if (argc != 4) {
        out_push(out, "ERR ARG");
        return;
    }
    int sid = 0;
    int lane = 0;
    int delta = 0;
    int turns = 0;
    if (!parse_int(tokens[0], &sid)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!parse_int(tokens[1], &lane) || !parse_int(tokens[2], &delta) || !parse_int(tokens[3], &turns)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!in_range(sid, 1, 1000000)) {
        out_push(out, "ERR ARG");
        return;
    }
    Strategy *strat = store_find(store, sid);
    if (strat == NULL) {
        out_push(out, "ERR NO_ID");
        return;
    }
    if (strat->games >= FROZEN_GAMES) {
        out_push(out, "ERR FROZEN");
        return;
    }
    if (!in_range(lane, 0, store->lanes - 1) || !in_range(delta, -POWER_MAX, POWER_MAX) || !in_range(turns, 0, 1000)) {
        out_push(out, "ERR ARG");
        return;
    }
    Snapshot snap;
    snapshot_of(strat, &snap);
    history_push(history, 'M', &snap);
    int source_lane = strat->lane;
    strat->lane = lane;
    strat->power = clamp_power(strat->power + delta);
    strat->turns += turns;
    strat->games += 1;
    bool won = strat->power >= 5000 && lane != source_lane;
    if (won) {
        strat->wins += 1;
    }
    snprintf(buf, sizeof(buf), "OK MOVE %d %s %d", sid, won ? "win" : "loss", strat->power);
    out_push(out, buf);
}

void delete_strategy(Store *store, History *history, char tokens[][TOKEN_MAX], int argc, Output *out) {
    char buf[OUT_LEN];
    if (argc != 1) {
        out_push(out, "ERR ARG");
        return;
    }
    int sid = 0;
    if (!parse_int(tokens[0], &sid) || !in_range(sid, 1, 1000000)) {
        out_push(out, "ERR ARG");
        return;
    }
    Strategy *strat = store_find(store, sid);
    if (strat == NULL) {
        out_push(out, "ERR NO_ID");
        return;
    }
    Snapshot snap;
    snapshot_of(strat, &snap);
    history_push(history, 'D', &snap);
    store_remove(store, sid);
    snprintf(buf, sizeof(buf), "OK DEL %d", sid);
    out_push(out, buf);
}
