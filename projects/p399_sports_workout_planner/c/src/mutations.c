#include "app.h"

void init_planner(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (state->ready) {
        copy_text(out, OUT_MAX, "ERR ALREADY_INIT");
        return;
    }
    if (count != 4) {
        copy_text(out, OUT_MAX, "ERR SYNTAX");
        return;
    }
    char sport[KIND_MAX];
    if (!parse_choice(tokens[1], SPORTS, 5, sport)) {
        copy_text(out, OUT_MAX, "ERR BAD_SPORT");
        return;
    }
    char goal[KIND_MAX];
    if (!parse_choice(tokens[2], GOALS, 4, goal)) {
        copy_text(out, OUT_MAX, "ERR BAD_GOAL");
        return;
    }
    int target = 0;
    if (!in_range(tokens[3], 1, 10000, &target)) {
        copy_text(out, OUT_MAX, "ERR BAD_ARG");
        return;
    }
    state->ready = 1;
    copy_text(state->sport, sizeof(state->sport), sport);
    copy_text(state->goal, sizeof(state->goal), goal);
    state->target = target;
    state->count = 0;
    state->history_count = 0;
    snprintf(out, OUT_MAX, "OK INIT %s %s target=%d", sport, goal, target);
}

void add_exercise(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (!state->ready) {
        copy_text(out, OUT_MAX, "ERR NO_INIT");
        return;
    }
    if (count != 7) {
        copy_text(out, OUT_MAX, "ERR SYNTAX");
        return;
    }
    char ex_id[ID_MAX];
    if (!parse_id(tokens[1], ex_id)) {
        copy_text(out, OUT_MAX, "ERR BAD_ID");
        return;
    }
    char kind[KIND_MAX];
    if (!parse_choice(tokens[2], TYPES, 3, kind)) {
        copy_text(out, OUT_MAX, "ERR BAD_TYPE");
        return;
    }
    int sets_count = 0;
    int reps = 0;
    int load = 0;
    int duration = 0;
    if (!in_range(tokens[3], 1, 20, &sets_count) ||
        !in_range(tokens[4], 0, 500, &reps) ||
        !in_range(tokens[5], 0, 500, &load) ||
        !in_range(tokens[6], 1, 600, &duration)) {
        copy_text(out, OUT_MAX, "ERR BAD_ARG");
        return;
    }
    if (lookup_exercise(state, ex_id) != NULL) {
        copy_text(out, OUT_MAX, "ERR DUP_ID");
        return;
    }
    Exercise record = create_record(ex_id, kind, sets_count, reps, load, duration);
    if (!insert_exercise(state, &record)) {
        copy_text(out, OUT_MAX, "ERR LIMIT");
        return;
    }
    record_action(state, "ADD", ex_id, NULL);
    snprintf(out, OUT_MAX, "OK ADD %s", ex_id);
}

void update_exercise(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (!state->ready) {
        copy_text(out, OUT_MAX, "ERR NO_INIT");
        return;
    }
    if (count != 6) {
        copy_text(out, OUT_MAX, "ERR SYNTAX");
        return;
    }
    char ex_id[ID_MAX];
    if (!parse_id(tokens[1], ex_id)) {
        copy_text(out, OUT_MAX, "ERR BAD_ID");
        return;
    }
    Exercise *target = lookup_exercise(state, ex_id);
    if (target == NULL) {
        copy_text(out, OUT_MAX, "ERR NOT_FOUND");
        return;
    }
    int sets_count = 0;
    int reps = 0;
    int load = 0;
    int duration = 0;
    if (!in_range(tokens[2], 1, 20, &sets_count) ||
        !in_range(tokens[3], 0, 500, &reps) ||
        !in_range(tokens[4], 0, 500, &load) ||
        !in_range(tokens[5], 1, 600, &duration)) {
        copy_text(out, OUT_MAX, "ERR BAD_ARG");
        return;
    }
    Exercise snapshot = *target;
    record_action(state, "UPDATE", ex_id, &snapshot);
    target->sets = sets_count;
    target->reps = reps;
    target->load = load;
    target->duration = duration;
    snprintf(out, OUT_MAX, "OK UPDATE %s", ex_id);
}

void remove_exercise(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (!state->ready) {
        copy_text(out, OUT_MAX, "ERR NO_INIT");
        return;
    }
    if (count != 2) {
        copy_text(out, OUT_MAX, "ERR SYNTAX");
        return;
    }
    char ex_id[ID_MAX];
    if (!parse_id(tokens[1], ex_id)) {
        copy_text(out, OUT_MAX, "ERR BAD_ID");
        return;
    }
    Exercise *target = lookup_exercise(state, ex_id);
    if (target == NULL) {
        copy_text(out, OUT_MAX, "ERR NOT_FOUND");
        return;
    }
    Exercise snapshot = *target;
    record_action(state, "REMOVE", ex_id, &snapshot);
    delete_exercise(state, ex_id);
    snprintf(out, OUT_MAX, "OK REMOVE %s", ex_id);
}

void log_session(State *state, char tokens[][TOKEN_MAX], int count, char *out) {
    if (!state->ready) {
        copy_text(out, OUT_MAX, "ERR NO_INIT");
        return;
    }
    if (count != 4) {
        copy_text(out, OUT_MAX, "ERR SYNTAX");
        return;
    }
    char ex_id[ID_MAX];
    if (!parse_id(tokens[1], ex_id)) {
        copy_text(out, OUT_MAX, "ERR BAD_ID");
        return;
    }
    Exercise *target = lookup_exercise(state, ex_id);
    if (target == NULL) {
        copy_text(out, OUT_MAX, "ERR NOT_FOUND");
        return;
    }
    int actual_reps = 0;
    int rpe = 0;
    if (!in_range(tokens[2], 0, 5000, &actual_reps) ||
        !in_range(tokens[3], 1, 10, &rpe)) {
        copy_text(out, OUT_MAX, "ERR BAD_ARG");
        return;
    }
    Exercise snapshot = *target;
    record_action(state, "LOG", ex_id, &snapshot);
    target->sessions += 1;
    target->total_reps += actual_reps;
    if (rpe > target->rpe_max) {
        target->rpe_max = rpe;
    }
    snprintf(out, OUT_MAX, "OK LOG %s sessions=%d reps=%d score=%d",
             ex_id, target->sessions, target->total_reps,
             record_score(target));
}
