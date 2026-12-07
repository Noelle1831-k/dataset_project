#include "app.h"

void handle_init(State *state, int argc, char **argv) {
    long long budget = 0;
    long long cap = 0;
    if (!has_arity(argc, 3)) {
        print_error("BAD_ARGS");
        return;
    }
    if (!parse_nonneg(argv[1], &budget) || !parse_positive(argv[2], &cap)) {
        print_error("BAD_NUM");
        return;
    }
    if (cap > 1000) {
        print_error("BAD_RANGE");
        return;
    }
    state_reset(state, budget, cap);
    printf("OK\n");
}

void handle_add(State *state, int argc, char **argv) {
    long long skill = 0;
    long long potential = 0;
    long long cost = 0;
    Player player;
    if (!state->initialized) {
        print_error("NO_INIT");
        return;
    }
    if (!has_arity(argc, 7)) {
        print_error("BAD_ARGS");
        return;
    }
    if (!token_ok(argv[1]) || !token_ok(argv[2]) || !token_ok(argv[3])) {
        print_error("BAD_ARGS");
        return;
    }
    if (!parse_nonneg(argv[4], &skill) || !parse_nonneg(argv[5], &potential) ||
        !parse_nonneg(argv[6], &cost)) {
        print_error("BAD_NUM");
        return;
    }
    if (skill > potential || potential > 100) {
        print_error("BAD_RANGE");
        return;
    }
    if (find_player(state, argv[1]) != NULL) {
        print_error("DUP_ID");
        return;
    }
    if (state->player_count >= MAX_POOL) {
        print_error("POOL_FULL");
        return;
    }
    memset(&player, 0, sizeof(player));
    if (!copy_token(player.id, argv[1]) || !copy_token(player.name, argv[2]) ||
        !copy_token(player.role, argv[3])) {
        print_error("BAD_ARGS");
        return;
    }
    player.skill = skill;
    player.potential = potential;
    player.cost = cost;
    player.signed_flag = 0;
    add_player(state, &player);
    record_action(state, "ADD", &player, state->budget, player.skill);
    printf("OK %s\n", player.id);
}

void handle_sign(State *state, int argc, char **argv) {
    Player *player;
    Player snapshot;
    long long previous_budget;
    if (!state->initialized) {
        print_error("NO_INIT");
        return;
    }
    if (!has_arity(argc, 2)) {
        print_error("BAD_ARGS");
        return;
    }
    player = find_player(state, argv[1]);
    if (player == NULL) {
        print_error("NOT_FOUND");
        return;
    }
    if (player->signed_flag) {
        print_error("ALREADY_SIGNED");
        return;
    }
    if (roster_count(state) >= (int)state->cap) {
        print_error("CAP_FULL");
        return;
    }
    if (state->budget < player->cost) {
        print_error("NO_BUDGET");
        return;
    }
    snapshot = clone_player(player);
    previous_budget = state->budget;
    player->signed_flag = 1;
    state->budget -= player->cost;
    record_action(state, "SIGN", &snapshot, previous_budget, snapshot.skill);
    printf("OK %lld %d\n", state->budget, roster_count(state));
}

void handle_release(State *state, int argc, char **argv) {
    Player *player;
    Player snapshot;
    long long previous_budget;
    long long refund;
    int index;
    if (!state->initialized) {
        print_error("NO_INIT");
        return;
    }
    if (!has_arity(argc, 2)) {
        print_error("BAD_ARGS");
        return;
    }
    player = find_player(state, argv[1]);
    if (player == NULL) {
        print_error("NOT_FOUND");
        return;
    }
    if (!player->signed_flag) {
        print_error("NOT_SIGNED");
        return;
    }
    index = find_player_index(state, player->id);
    snapshot = clone_player(player);
    previous_budget = state->budget;
    refund = player->cost / 2;
    remove_at(state, index);
    state->budget += refund;
    record_action(state, "RELEASE", &snapshot, previous_budget, snapshot.skill);
    printf("OK %lld %lld\n", refund, state->budget);
}

void handle_train(State *state, int argc, char **argv) {
    Player *player;
    Player snapshot;
    long long previous_budget;
    long long delta = 0;
    long long train_cost;
    if (!state->initialized) {
        print_error("NO_INIT");
        return;
    }
    if (!has_arity(argc, 3)) {
        print_error("BAD_ARGS");
        return;
    }
    if (!parse_positive(argv[2], &delta) || delta > 10) {
        print_error("BAD_NUM");
        return;
    }
    player = find_player(state, argv[1]);
    if (player == NULL) {
        print_error("NOT_FOUND");
        return;
    }
    if (!player->signed_flag) {
        print_error("NOT_SIGNED");
        return;
    }
    if (player->skill + delta > player->potential) {
        print_error("BAD_RANGE");
        return;
    }
    train_cost = delta * 3;
    if (state->budget < train_cost) {
        print_error("NO_BUDGET");
        return;
    }
    snapshot = clone_player(player);
    previous_budget = state->budget;
    player->skill += delta;
    state->budget -= train_cost;
    record_action(state, "TRAIN", &snapshot, previous_budget, snapshot.skill);
    printf("OK %lld %lld\n", player->skill, state->budget);
}
