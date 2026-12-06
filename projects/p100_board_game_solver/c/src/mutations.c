#include "app.h"

void cmd_init(GameState *state, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int n = 0;
    if (!parse_positive(tokens[1], 1, MAX_BOARD, &n) || !board_capacity_ok(n)) {
        printf("ERR RANGE\n");
        return;
    }
    reset_state(state, n);
    printf("OK INIT %d\n", n);
}

void cmd_seed(GameState *state, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    int pos = 0;
    if (!parse_positive(tokens[1], 0, state->n - 1, &pos)) {
        printf("ERR RANGE\n");
        return;
    }
    int value = 0;
    if (!parse_positive(tokens[2], 0, MAX_CELL, &value)) {
        printf("ERR RANGE\n");
        return;
    }
    HistoryEntry entry;
    entry.kind = KIND_SEED;
    entry.id[0] = '\0';
    entry.pos = 0;
    entry.res = 0;
    entry.score = 0;
    entry.cell = pos;
    entry.value = cell_value(state, pos);
    if (!history_push(state, &entry)) {
        printf("ERR RANGE\n");
        return;
    }
    set_cell(state, pos, value);
    state->tick += 1;
    printf("OK SEED %d %d\n", pos, value);
}

void cmd_add(GameState *state, char tokens[][TOKEN_LEN], int count) {
    if (count != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    const char *pid = tokens[1];
    if (!is_identifier(pid)) {
        printf("ERR ARG\n");
        return;
    }
    int pos = 0;
    if (!parse_positive(tokens[2], 0, state->n - 1, &pos)) {
        printf("ERR RANGE\n");
        return;
    }
    int res = 0;
    if (!parse_positive(tokens[3], 0, MAX_RESOURCE, &res)) {
        printf("ERR RANGE\n");
        return;
    }
    if (get_player(state, pid) != NULL) {
        printf("ERR DUP\n");
        return;
    }
    if (!add_player(state, pid, pos, res)) {
        printf("ERR RANGE\n");
        return;
    }
    HistoryEntry entry;
    entry.kind = KIND_ADD;
    strcpy(entry.id, pid);
    entry.pos = 0;
    entry.res = 0;
    entry.score = 0;
    entry.cell = 0;
    entry.value = 0;
    if (!history_push(state, &entry)) {
        printf("ERR RANGE\n");
        return;
    }
    state->tick += 1;
    printf("OK ADD %s %d %d\n", pid, pos, res);
}

void cmd_move(GameState *state, char tokens[][TOKEN_LEN], int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    const char *pid = tokens[1];
    if (!is_identifier(pid)) {
        printf("ERR ARG\n");
        return;
    }
    Player *player = get_player(state, pid);
    if (player == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    long long steps = 0;
    if (!parse_integer(tokens[2], &steps)) {
        printf("ERR ARG\n");
        return;
    }
    long long magnitude = steps < 0 ? -steps : steps;
    if (steps == 0 || magnitude > MAX_STEPS) {
        printf("ERR RANGE\n");
        return;
    }
    int cost = (int)magnitude * 2;
    if (cost > player->res) {
        printf("ERR RESOURCE\n");
        return;
    }
    int target = clamp_int(player->pos + (int)steps, 0, state->n - 1);
    int gain = cell_value(state, target);
    HistoryEntry entry;
    entry.kind = KIND_MOVE;
    strcpy(entry.id, pid);
    entry.pos = player->pos;
    entry.res = player->res;
    entry.score = player->score;
    entry.cell = target;
    entry.value = gain;
    if (!history_push(state, &entry)) {
        printf("ERR RANGE\n");
        return;
    }
    collect_cell(state, target);
    player->pos = target;
    player->res = player->res - cost;
    player->score = player->score + gain;
    state->tick += 1;
    printf("OK MOVE %s %d %d %d\n", pid, target, gain, player->res);
}

void cmd_act(GameState *state, char tokens[][TOKEN_LEN], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    const char *pid = tokens[1];
    if (!is_identifier(pid)) {
        printf("ERR ARG\n");
        return;
    }
    Player *player = get_player(state, pid);
    if (player == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    int gain = cell_value(state, player->pos);
    if (gain == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    if (player->res < 1) {
        printf("ERR RESOURCE\n");
        return;
    }
    HistoryEntry entry;
    entry.kind = KIND_ACT;
    strcpy(entry.id, pid);
    entry.pos = player->pos;
    entry.res = player->res;
    entry.score = player->score;
    entry.cell = player->pos;
    entry.value = gain;
    if (!history_push(state, &entry)) {
        printf("ERR RANGE\n");
        return;
    }
    collect_cell(state, player->pos);
    player->res = player->res - 1;
    player->score = player->score + gain;
    state->tick += 1;
    printf("OK ACT %s %d %d\n", pid, gain, player->score);
}
