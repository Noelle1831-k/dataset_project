#include "app.h"

void do_init(Store *st, char fields[][FIELD_MAX], int n) {
    long long target = 0;
    long long turns = 0;
    if (n != 4) {
        print_err("SYNTAX");
        return;
    }
    if (!valid_token(fields[1])) {
        print_err("TOKEN");
        return;
    }
    if (!int_arg(fields[2], 0, MAX_TARGET, &target)) {
        return;
    }
    if (!int_arg(fields[3], 1, MAX_TURNS, &turns)) {
        return;
    }
    if (st->active) {
        print_err("INIT");
        return;
    }
    store_init(st, fields[1], target, turns);
    printf("OK INIT %s %lld %lld\n", fields[1], target, turns);
}

void do_add(Store *st, History *hist, char fields[][FIELD_MAX], int n) {
    long long points = 0;
    long long risk = 0;
    Play play;
    if (n != 5) {
        print_err("SYNTAX");
        return;
    }
    if (!valid_token(fields[1]) || !valid_token(fields[2])) {
        print_err("TOKEN");
        return;
    }
    if (!int_arg(fields[3], -MAX_POINTS, MAX_POINTS, &points)) {
        return;
    }
    if (!int_arg(fields[4], 0, MAX_RISK, &risk)) {
        return;
    }
    if (store_has(st, fields[1])) {
        print_err("DUP");
        return;
    }
    if (store_at_capacity(st)) {
        print_err("CAP");
        return;
    }
    long long turn = store_next_turn(st);
    make_play(&play, fields[1], fields[2], points, risk, turn);
    store_insert(st, &play);
    hist_record(hist, OP_ADD, &play);
    printf("OK ADD %s %lld\n", fields[1], turn);
}

void do_upd(Store *st, History *hist, char fields[][FIELD_MAX], int n) {
    long long points = 0;
    long long risk = 0;
    int idx = 0;
    if (n != 4) {
        print_err("SYNTAX");
        return;
    }
    if (!valid_token(fields[1])) {
        print_err("TOKEN");
        return;
    }
    if (!int_arg(fields[2], -MAX_POINTS, MAX_POINTS, &points)) {
        return;
    }
    if (!int_arg(fields[3], 0, MAX_RISK, &risk)) {
        return;
    }
    idx = store_index_of(st, fields[1]);
    if (idx < 0) {
        print_err("NOT_FOUND");
        return;
    }
    hist_record(hist, OP_UPD, &st->plays[idx]);
    st->plays[idx].points = points;
    st->plays[idx].risk = risk;
    printf("OK UPD %s\n", fields[1]);
}

void do_del(Store *st, History *hist, char fields[][FIELD_MAX], int n) {
    int idx = 0;
    if (n != 2) {
        print_err("SYNTAX");
        return;
    }
    if (!valid_token(fields[1])) {
        print_err("TOKEN");
        return;
    }
    idx = store_index_of(st, fields[1]);
    if (idx < 0) {
        print_err("NOT_FOUND");
        return;
    }
    hist_record(hist, OP_DEL, &st->plays[idx]);
    store_remove_at(st, idx);
    printf("OK DEL %s\n", fields[1]);
}
