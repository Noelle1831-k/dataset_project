#include "app.h"

#define REFUND_NUM 2
#define REFUND_DEN 5
#define REWARD_WIN 50
#define REWARD_DRAW 20
#define REWARD_LOSS 5

void cmd_scout(State *state, char **args, int argc, char *out, int cap) {
    if (argc < 4 || argc > 5) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    int aid = 0;
    if (!parse_bounded(args[0], 1, 9999, &aid)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    if (!is_role(args[1])) {
        out_append(out, cap, "ERR ROLE");
        return;
    }
    int cost = 0;
    int skill = 0;
    if (!parse_bounded(args[2], 0, 10000, &cost) ||
        !parse_bounded(args[3], 0, MAX_SKILL, &skill)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    char name[NAME_CAP];
    if (argc == 5) {
        if (!is_name(args[4])) {
            out_append(out, cap, "ERR SYNTAX");
            return;
        }
        snprintf(name, NAME_CAP, "%s", args[4]);
    } else {
        snprintf(name, NAME_CAP, "P%d", aid);
    }
    if (find_athlete(state, aid) >= 0) {
        out_append(out, cap, "ERR DUP_ID");
        return;
    }
    if (state->roster_count >= CAPACITY) {
        out_append(out, cap, "ERR CAPACITY");
        return;
    }
    if (cost > state->budget) {
        out_append(out, cap, "ERR BUDGET");
        return;
    }
    history_begin(state, "SCOUT", args[0]);
    state->budget -= cost;
    Athlete athlete;
    athlete.id = aid;
    snprintf(athlete.name, NAME_CAP, "%s", name);
    snprintf(athlete.role, ROLE_CAP, "%s", args[1]);
    athlete.cost = cost;
    athlete.skill = skill;
    athlete.matches = 0;
    add_athlete(state, &athlete);
    state->tick += 1;
    history_commit(state);
    out_append(out, cap, "OK SCOUT %d budget=%d", aid, state->budget);
}

int train_gain(int skill) {
    return 1 + (MAX_SKILL - skill) / 25;
}

void cmd_train(State *state, char **args, int argc, char *out, int cap) {
    if (argc != 2) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    int aid = 0;
    int units = 0;
    if (!parse_bounded(args[0], 1, 9999, &aid) ||
        !parse_bounded(args[1], 1, MAX_UNITS, &units)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    int slot = find_athlete(state, aid);
    if (slot < 0) {
        out_append(out, cap, "ERR NO_ID");
        return;
    }
    int fee = units * TRAIN_FEE;
    if (fee > state->budget) {
        out_append(out, cap, "ERR BUDGET");
        return;
    }
    history_begin(state, "TRAIN", args[0]);
    state->budget -= fee;
    int done = 0;
    while (done < units && state->roster[slot].skill < MAX_SKILL) {
        int next = state->roster[slot].skill + train_gain(state->roster[slot].skill);
        state->roster[slot].skill = clamp_int(next, 0, MAX_SKILL);
        done += 1;
    }
    state->tick += 1;
    history_commit(state);
    out_append(out, cap, "OK TRAIN %d skill=%d cost=%d", aid,
               state->roster[slot].skill, fee);
}

void cmd_cut(State *state, char **args, int argc, char *out, int cap) {
    if (argc != 1) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    int aid = 0;
    if (!parse_bounded(args[0], 1, 9999, &aid)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    int slot = find_athlete(state, aid);
    if (slot < 0) {
        out_append(out, cap, "ERR NO_ID");
        return;
    }
    int refund = (state->roster[slot].cost * REFUND_NUM) / REFUND_DEN;
    history_begin(state, "CUT", args[0]);
    remove_athlete(state, aid);
    state->budget += refund;
    state->tick += 1;
    history_commit(state);
    out_append(out, cap, "OK CUT %d refund=%d", aid, refund);
}

void cmd_match(State *state, char **args, int argc, char *out, int cap) {
    if (argc != 2) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    int power = 0;
    int defense = 0;
    if (!parse_bounded(args[0], 1, 100, &power) ||
        !parse_bounded(args[1], 1, 100, &defense)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    if (state->roster_count == 0) {
        out_append(out, cap, "ERR EMPTY");
        return;
    }
    int atk = attack_rating(state);
    int dfn = defense_rating(state);
    char arg[ARG_CAP];
    snprintf(arg, ARG_CAP, "%d/%d", power, defense);
    history_begin(state, "MATCH", arg);
    state->tick += 1;
    int ours = (atk * 3) / (defense + 60);
    int theirs = (power * 3) / (dfn + 60);
    const char *result = "LOSS";
    int points = 0;
    int reward = REWARD_LOSS;
    if (ours > theirs) {
        result = "WIN";
        points = 3;
        reward = REWARD_WIN;
    } else if (ours == theirs) {
        result = "DRAW";
        points = 1;
        reward = REWARD_DRAW;
    }
    state->budget += reward;
    if (state->match_count < MATCH_CAP) {
        MatchEntry *entry = &state->matches[state->match_count];
        entry->tick = state->tick;
        entry->power = power;
        entry->defense = defense;
        entry->ours = ours;
        entry->theirs = theirs;
        snprintf(entry->result, 5, "%s", result);
        entry->points = points;
        state->match_count += 1;
    }
    for (int index = 0; index < state->roster_count; index += 1) {
        state->roster[index].matches += 1;
    }
    history_commit(state);
    out_append(out, cap, "OK MATCH ours=%d theirs=%d result=%s points=%d budget=%d",
               ours, theirs, result, points, state->budget);
}
