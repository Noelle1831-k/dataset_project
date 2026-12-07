#include "app.h"

static int require_ready(const Store *store) {
    if (!store->ready) {
        printf("ERR INIT\n");
        return 0;
    }
    return 1;
}

void do_init(Store *store, History *hist, char **tok, int ntok) {
    int rooms = 0;
    int gold = 0;
    if (!tok_arity(tok, ntok, 3)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int_range(tok[1], 1, 40, &rooms)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!parse_int_range(tok[2], 0, 100000, &gold)) {
        printf("ERR RANGE\n");
        return;
    }
    store_reset(store, rooms, gold);
    history_clear(hist);
    printf("OK INIT %d %d\n", rooms, gold);
}

void do_add(Store *store, History *hist, char **tok, int ntok) {
    int room = 0;
    int difficulty = 0;
    int reward = 0;
    int pid = 0;
    if (!require_ready(store)) {
        return;
    }
    if (!tok_arity(tok, ntok, 5)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_room(tok[1], store->rooms, &room)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!kind_valid(tok[2])) {
        printf("ERR KIND\n");
        return;
    }
    if (!parse_int_range(tok[3], 1, 100, &difficulty)) {
        printf("ERR RANGE\n");
        return;
    }
    if (!parse_int_range(tok[4], 0, 5000, &reward)) {
        printf("ERR RANGE\n");
        return;
    }
    history_push(hist, store_snapshot(store));
    pid = store_add(store, room, tok[2], difficulty, reward);
    printf("OK ADD %d\n", pid);
}

void do_hint(Store *store, History *hist, char **tok, int ntok) {
    int pid = 0;
    Puzzle *puzzle;
    if (!require_ready(store)) {
        return;
    }
    if (!tok_arity(tok, ntok, 2)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(tok[1], &pid) || pid < 1) {
        printf("ERR ARG\n");
        return;
    }
    puzzle = store_find(store, pid);
    if (puzzle == NULL) {
        printf("ERR ID\n");
        return;
    }
    if (puzzle->solved == 1) {
        printf("ERR SOLVED\n");
        return;
    }
    if (puzzle->hints >= 3) {
        printf("ERR HINTS\n");
        return;
    }
    if (store->gold < 5) {
        printf("ERR GOLD\n");
        return;
    }
    history_push(hist, store_snapshot(store));
    puzzle->hints += 1;
    store->gold -= 5;
    printf("OK HINT %d %d %d\n", pid, puzzle->hints, store->gold);
}

void do_solve(Store *store, History *hist, char **tok, int ntok) {
    int pid = 0;
    int cost = 0;
    int gain = 0;
    Puzzle *puzzle;
    if (!require_ready(store)) {
        return;
    }
    if (!tok_arity(tok, ntok, 2)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_int(tok[1], &pid) || pid < 1) {
        printf("ERR ARG\n");
        return;
    }
    puzzle = store_find(store, pid);
    if (puzzle == NULL) {
        printf("ERR ID\n");
        return;
    }
    if (puzzle->solved == 1) {
        printf("ERR SOLVED\n");
        return;
    }
    if (puzzle->room != store->room) {
        printf("ERR ROOM\n");
        return;
    }
    cost = puzzle->difficulty / 2 + puzzle->hints * 3;
    if (store->gold < cost) {
        printf("ERR GOLD\n");
        return;
    }
    gain = (puzzle->reward * 100 + puzzle->difficulty * 5) /
           (puzzle->difficulty + puzzle->hints * 2 + 1);
    history_push(hist, store_snapshot(store));
    puzzle->solved = 1;
    store->gold = store->gold - cost + puzzle->reward;
    store->score += gain;
    printf("OK SOLVE %d %d %d\n", pid, gain, store->gold);
}

void do_move(Store *store, History *hist, char **tok, int ntok) {
    int target = 0;
    int distance = 0;
    int cost = 0;
    if (!require_ready(store)) {
        return;
    }
    if (!tok_arity(tok, ntok, 2)) {
        printf("ERR ARG\n");
        return;
    }
    if (!parse_room(tok[1], store->rooms, &target)) {
        printf("ERR RANGE\n");
        return;
    }
    if (target == store->room) {
        printf("ERR SAME\n");
        return;
    }
    distance = target - store->room;
    if (distance < 0) {
        distance = -distance;
    }
    cost = distance * 2;
    if (store->gold < cost) {
        printf("ERR GOLD\n");
        return;
    }
    history_push(hist, store_snapshot(store));
    store->gold -= cost;
    store->moves += 1;
    store->room = target;
    printf("OK MOVE %d %d %d\n", target, cost, store->gold);
}
