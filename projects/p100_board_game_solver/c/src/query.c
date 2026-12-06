#include "app.h"

void print_player_state(const Player *player) {
    printf("STATE %s %d %d %d\n", player->id, player->pos, player->res, player->score);
}

void cmd_query(GameState *state, char tokens[][TOKEN_LEN], int count) {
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
    print_player_state(player);
}

void cmd_cells(GameState *state, char tokens[][TOKEN_LEN], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!is_ready(state)) {
        printf("ERR NOBOARD\n");
        return;
    }
    printf("CELLS %d", state->n);
    for (int index = 0; index < state->n; ++index) {
        printf(" %d", state->cells[index]);
    }
    printf("\n");
}

int cell_at(const GameState *state, int pos) {
    if (!in_bounds(state, pos)) {
        return 0;
    }
    return state->cells[pos];
}

int active_players(const GameState *state, Player *out, int cap) {
    int total = state->player_count < cap ? state->player_count : cap;
    for (int index = 0; index < total; ++index) {
        out[index] = state->players[index];
    }
    return total;
}
