#include "app.h"

void mut_init(State *state, const TokenList *cmd) {
    int track_len = 0;
    int time_limit = 0;
    int fuel_cap = 0;
    if (cmd->count != 4 ||
        !parse_int(cmd->item[1], 10, 100000, &track_len) ||
        !parse_int(cmd->item[2], 1, 100000, &time_limit) ||
        !parse_int(cmd->item[3], 1, 100000, &fuel_cap)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    store_init(state, track_len, time_limit, fuel_cap);
    printf("OK INIT %d %d %d\n", track_len, time_limit, fuel_cap);
}

void mut_add(State *state, const TokenList *cmd) {
    int speed = 0;
    int eff = 0;
    if (cmd->count != 4) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(cmd->item[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!parse_int(cmd->item[2], 10, 500, &speed) ||
        !parse_int(cmd->item[3], 1, 100, &eff)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (store_find_index(state, cmd->item[1]) >= 0) {
        printf("ERR DUP_ID\n");
        return;
    }
    if (state->count >= MAX_CARS) {
        printf("ERR CAPACITY\n");
        return;
    }
    if (!history_record(state, "ADD")) {
        printf("ERR HISTORY_FULL\n");
        return;
    }
    store_add(state, cmd->item[1], speed, eff);
    printf("OK ADD %s\n", cmd->item[1]);
}

void mut_tune(State *state, const TokenList *cmd) {
    int speed = 0;
    int eff = 0;
    if (cmd->count != 4) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(cmd->item[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    Car *car = store_find(state, cmd->item[1]);
    if (car == NULL) {
        printf("ERR NO_CAR\n");
        return;
    }
    if (!parse_int(cmd->item[2], 10, 500, &speed) ||
        !parse_int(cmd->item[3], 1, 100, &eff)) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!history_record(state, "TUNE")) {
        printf("ERR HISTORY_FULL\n");
        return;
    }
    car->speed = speed;
    car->eff = eff;
    printf("OK TUNE %s %d %d\n", cmd->item[1], speed, eff);
}

void mut_retire(State *state, const TokenList *cmd) {
    if (cmd->count != 2) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(cmd->item[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    int index = store_find_index(state, cmd->item[1]);
    if (index < 0) {
        printf("ERR NO_CAR\n");
        return;
    }
    if (!history_record(state, "RETIRE")) {
        printf("ERR HISTORY_FULL\n");
        return;
    }
    store_remove(state, index);
    state->retired += 1;
    printf("OK RETIRE %s\n", cmd->item[1]);
}

void mut_drive(State *state, const TokenList *cmd) {
    int gear = 0;
    if (cmd->count != 3) {
        printf("ERR BAD_ARGS\n");
        return;
    }
    if (!parse_id(cmd->item[1])) {
        printf("ERR BAD_ID\n");
        return;
    }
    if (!parse_int(cmd->item[2], 1, 5, &gear)) {
        printf("ERR BAD_GEAR\n");
        return;
    }
    Car *car = store_find(state, cmd->item[1]);
    if (car == NULL) {
        printf("ERR NO_CAR\n");
        return;
    }
    if (car->finished) {
        printf("ERR FINISHED\n");
        return;
    }
    int distance = (car->speed * gear + 9) / 10;
    int fuel_used = (distance + car->eff - 1) / car->eff;
    if (fuel_used < 1) {
        fuel_used = 1;
    }
    if (car->fuel < fuel_used) {
        printf("ERR NO_FUEL\n");
        return;
    }
    if (car->elapsed + gear > state->time_limit) {
        printf("ERR NO_TIME\n");
        return;
    }
    if (!history_record(state, "DRIVE")) {
        printf("ERR HISTORY_FULL\n");
        return;
    }
    int old_pos = car->pos;
    car->pos = old_pos + distance;
    if (car->pos > state->track_len) {
        car->pos = state->track_len;
    }
    car->elapsed += gear;
    car->fuel -= fuel_used;
    car->points += distance;
    for (int position = old_pos + 1; position <= car->pos; position += 1) {
        if (position % 6 == 0) {
            car->points += 20;
        }
        if (position % 11 == 0) {
            car->points -= 15;
            if (car->points < 0) {
                car->points = 0;
            }
        }
    }
    if (car->pos >= state->track_len) {
        car->finished = 1;
    }
    printf("OK DRIVE %s %d %d %d %d %s\n", cmd->item[1], car->pos, car->elapsed,
           car->fuel, car->points, car->finished ? "FIN" : "RUN");
}
