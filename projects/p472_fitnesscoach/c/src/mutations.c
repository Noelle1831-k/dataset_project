#include "app.h"

static void push_undo(AppState *state, const UndoRec *rec) {
    if (state->undo_count < MAX_UNDO) {
        state->undo[state->undo_count] = *rec;
        state->undo_count += 1;
    }
}

void cmd_ex(AppState *state, const Tokens *args, Lines *out) {
    if (args->count != 8) {
        lines_add(out, "ERR ARG");
        return;
    }
    const char *eid = args->tokens[1];
    const char *name = args->tokens[2];
    if (!is_word(eid) || !is_word(name)) {
        lines_add(out, "ERR ARG");
        return;
    }
    if (muscle_rank(args->tokens[3]) >= MUSCLE_COUNT || equip_index(args->tokens[4]) < 0) {
        lines_add(out, "ERR ARG");
        return;
    }
    int duration = 0;
    int intensity = 0;
    int cal = 0;
    if (!parse_int(args->tokens[5], 1, 240, &duration) ||
        !parse_int(args->tokens[6], 1, 5, &intensity) ||
        !parse_int(args->tokens[7], 1, 100, &cal)) {
        lines_add(out, "ERR ARG");
        return;
    }
    if (find_ex(state, eid) != NULL) {
        lines_add(out, "ERR DUP");
        return;
    }
    if (state->exercise_count >= MAX_EX) {
        lines_add(out, "ERR ARG");
        return;
    }
    Exercise *slot = &state->exercises[state->exercise_count];
    memset(slot, 0, sizeof(Exercise));
    snprintf(slot->eid, NAME_LEN, "%s", eid);
    snprintf(slot->name, NAME_LEN, "%s", name);
    snprintf(slot->muscle, NAME_LEN, "%s", args->tokens[3]);
    snprintf(slot->equip, NAME_LEN, "%s", args->tokens[4]);
    slot->duration = duration;
    slot->intensity = intensity;
    slot->cal = cal;
    state->exercise_count += 1;
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = 0;
    snprintf(rec.key, NAME_LEN, "%s", eid);
    push_undo(state, &rec);
    snprintf(out->lines[out->count], LINE_LEN, "OK EX %s", eid);
    out->count += 1;
}

void cmd_usr(AppState *state, const Tokens *args, Lines *out) {
    if (args->count != 6) {
        lines_add(out, "ERR ARG");
        return;
    }
    const char *uid = args->tokens[1];
    if (!is_word(uid)) {
        lines_add(out, "ERR ARG");
        return;
    }
    bool known_goal = false;
    for (int i = 0; i < GOAL_COUNT; ++i) {
        if (strcmp(GOAL_NAMES[i], args->tokens[2]) == 0) {
            known_goal = true;
        }
    }
    if (!known_goal) {
        lines_add(out, "ERR ARG");
        return;
    }
    int level = 0;
    int mask = 0;
    int duration = 0;
    if (!parse_int(args->tokens[3], 1, 3, &level) ||
        !parse_equip_list(args->tokens[4], &mask) ||
        !parse_int(args->tokens[5], 10, 600, &duration)) {
        lines_add(out, "ERR ARG");
        return;
    }
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = 2;
    snprintf(rec.key, NAME_LEN, "%s", uid);
    User *user = find_user(state, uid);
    if (user == NULL) {
        if (state->user_count >= MAX_USERS) {
            lines_add(out, "ERR ARG");
            return;
        }
        user = &state->users[state->user_count];
        memset(user, 0, sizeof(User));
        snprintf(user->uid, NAME_LEN, "%s", uid);
        user->level = 1;
        user->max_duration = 60;
        state->user_count += 1;
        rec.has_prev = false;
    } else {
        rec.has_prev = true;
        snprintf(rec.prev_goal, NAME_LEN, "%s", user->goal);
        rec.prev_level = user->level;
        rec.prev_mask = user->equip_mask;
        rec.prev_duration = user->max_duration;
    }
    push_undo(state, &rec);
    snprintf(user->goal, NAME_LEN, "%s", args->tokens[2]);
    user->level = level;
    user->equip_mask = mask;
    user->max_duration = duration;
    snprintf(out->lines[out->count], LINE_LEN, "OK USR %s", uid);
    out->count += 1;
}

void cmd_log(AppState *state, const Tokens *args, Lines *out) {
    if (args->count != 4) {
        lines_add(out, "ERR ARG");
        return;
    }
    User *user = find_user(state, args->tokens[1]);
    if (user == NULL) {
        lines_add(out, "ERR NOUSER");
        return;
    }
    Exercise *exercise = find_ex(state, args->tokens[2]);
    if (exercise == NULL) {
        lines_add(out, "ERR NOEX");
        return;
    }
    int minutes = 0;
    if (!parse_int(args->tokens[3], 1, exercise->duration, &minutes)) {
        lines_add(out, "ERR RANGE");
        return;
    }
    if (user->session_count >= MAX_SESSIONS) {
        lines_add(out, "ERR RANGE");
        return;
    }
    int calories = minutes * exercise->cal;
    state->seq += 1;
    Session *session = &user->sessions[user->session_count];
    snprintf(session->ex_id, NAME_LEN, "%s", args->tokens[2]);
    snprintf(session->muscle, NAME_LEN, "%s", exercise->muscle);
    session->minutes = minutes;
    session->calories = calories;
    user->session_count += 1;
    user->total_min += minutes;
    user->total_cal += calories;
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = 3;
    snprintf(rec.key, NAME_LEN, "%s", args->tokens[1]);
    push_undo(state, &rec);
    snprintf(out->lines[out->count], LINE_LEN, "OK LOG %s %s %d %d %d",
             args->tokens[1], args->tokens[2], minutes, calories, user->session_count);
    out->count += 1;
}

void cmd_del(AppState *state, const Tokens *args, Lines *out) {
    if (args->count != 2) {
        lines_add(out, "ERR ARG");
        return;
    }
    Exercise *exercise = find_ex(state, args->tokens[1]);
    if (exercise == NULL) {
        lines_add(out, "ERR NOEX");
        return;
    }
    UndoRec rec;
    memset(&rec, 0, sizeof(rec));
    rec.kind = 1;
    snprintf(rec.key, NAME_LEN, "%s", args->tokens[1]);
    rec.ex = *exercise;
    push_undo(state, &rec);
    remove_ex(state, args->tokens[1]);
    snprintf(out->lines[out->count], LINE_LEN, "OK DEL %s", args->tokens[1]);
    out->count += 1;
}
