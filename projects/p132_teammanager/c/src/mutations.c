#include "app.h"

void cmd_init(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    int budget = 0;
    int limit = 0;
    if (!arity(count, 3)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!parse_int_arg(tokens[1], 0, 100000000, &budget) ||
        !parse_int_arg(tokens[2], 1, 30, &limit)) {
        out_push(out, "ERR ARG");
        return;
    }
    new_state(state, budget, limit);
    out_pushf(out, "OK INIT budget=%d roster=%d", budget, limit);
}

void cmd_sign(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    char role[4] = {0};
    int skill = 0;
    int salary = 0;
    int cost;
    int ok_role;
    int ok_skill;
    int ok_salary;
    if (!arity(count, 5)) {
        out_push(out, "ERR ARG");
        return;
    }
    ok_role = parse_role(tokens[2], role);
    ok_skill = parse_int_arg(tokens[3], 1, 99, &skill);
    ok_salary = parse_int_arg(tokens[4], 1, 100000, &salary);
    if (!valid_id(tokens[1]) || !ok_role || !ok_skill || !ok_salary) {
        out_push(out, "ERR ARG");
        return;
    }
    if (find_player(state, tokens[1]) != NULL) {
        out_push(out, "ERR DUP_ID");
        return;
    }
    if (state->player_count >= state->roster_limit) {
        out_push(out, "ERR ROSTER_FULL");
        return;
    }
    cost = salary * 3;
    if (cost > state->budget) {
        out_push(out, "ERR BUDGET");
        return;
    }
    history_push(state);
    state->budget -= cost;
    make_player(&state->players[state->player_count], tokens[1], role, skill, salary);
    state->player_count += 1;
    out_pushf(out, "OK SIGN %s cost=%d budget=%d", tokens[1], cost, state->budget);
}

void cmd_train(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    int delta = 0;
    int cost;
    int raised;
    Player *player;
    if (!arity(count, 3)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!valid_id(tokens[1]) || !parse_int_arg(tokens[2], 1, 20, &delta)) {
        out_push(out, "ERR ARG");
        return;
    }
    player = find_player(state, tokens[1]);
    if (player == NULL) {
        out_push(out, "ERR NO_PLAYER");
        return;
    }
    if (player->skill + delta > 99) {
        out_push(out, "ERR SKILL_MAX");
        return;
    }
    cost = delta * 250;
    if (cost > state->budget) {
        out_push(out, "ERR BUDGET");
        return;
    }
    history_push(state);
    state->budget -= cost;
    player->skill += delta;
    raised = player->fatigue + delta * 2;
    player->fatigue = raised < 100 ? raised : 100;
    out_pushf(out, "OK TRAIN %s skill=%d fatigue=%d cost=%d", tokens[1],
              player->skill, player->fatigue, cost);
}

void cmd_release(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    int index = -1;
    int i;
    int refund;
    if (!arity(count, 2)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!valid_id(tokens[1])) {
        out_push(out, "ERR ARG");
        return;
    }
    for (i = 0; i < state->player_count; i += 1) {
        if (strcmp(state->players[i].id, tokens[1]) == 0) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        out_push(out, "ERR NO_PLAYER");
        return;
    }
    refund = state->players[index].salary / 2;
    history_push(state);
    for (i = index; i < state->player_count - 1; i += 1) {
        state->players[i] = state->players[i + 1];
    }
    state->player_count -= 1;
    state->budget += refund;
    out_pushf(out, "OK RELEASE %s refund=%d budget=%d", tokens[1], refund,
              state->budget);
}

void cmd_match(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    int opponent = 0;
    int power;
    int foe;
    int diff;
    int gain;
    int points;
    int raised;
    int i;
    const char *result;
    if (!arity(count, 2)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!parse_int_arg(tokens[1], 1, 100, &opponent)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (state->player_count < 3) {
        out_push(out, "ERR LINEUP");
        return;
    }
    power = team_power(state);
    foe = opponent * 10;
    diff = power - foe;
    result = "loss";
    gain = 400;
    points = 0;
    if (diff > 0) {
        result = "win";
        gain = 4000 + diff * 5;
        points = 3;
        state->wins += 1;
    } else if (diff == 0) {
        result = "draw";
        gain = 1500;
        points = 1;
        state->draws += 1;
    } else {
        state->losses += 1;
    }
    history_push(state);
    state->budget += gain;
    state->points += points;
    state->matches += 1;
    state->tick += 1;
    for (i = 0; i < state->player_count; i += 1) {
        raised = state->players[i].fatigue + 10;
        state->players[i].fatigue = raised < 100 ? raised : 100;
    }
    out_pushf(out, "OK MATCH %s power=%d foe=%d points=%d budget=%d tick=%d",
              result, power, foe, state->points, state->budget, state->tick);
}

void cmd_undo(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    (void)tokens;
    Snapshot snap;
    int restored;
    if (!arity(count, 1)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!history_pop(state, &snap)) {
        out_push(out, "ERR NO_UNDO");
        return;
    }
    restored = history_restore(state, &snap);
    out_pushf(out, "OK UNDO tick=%d budget=%d players=%d", state->tick,
              state->budget, restored);
}
