#include "app.h"

void revert(AppState *state, const UndoRec *rec, char *buf, size_t cap) {
    if (rec->kind == 0) {
        remove_ex(state, rec->key);
        snprintf(buf, cap, "OK UNDO EX %s", rec->key);
        return;
    }
    if (rec->kind == 1) {
        if (state->exercise_count < MAX_EX) {
            state->exercises[state->exercise_count] = rec->ex;
            state->exercise_count += 1;
        }
        snprintf(buf, cap, "OK UNDO DEL %s", rec->key);
        return;
    }
    if (rec->kind == 2) {
        if (!rec->has_prev) {
            for (int i = 0; i < state->user_count; ++i) {
                if (strcmp(state->users[i].uid, rec->key) == 0) {
                    for (int j = i; j + 1 < state->user_count; ++j) {
                        state->users[j] = state->users[j + 1];
                    }
                    state->user_count -= 1;
                    break;
                }
            }
            snprintf(buf, cap, "OK UNDO USR %s", rec->key);
            return;
        }
        User *user = find_user(state, rec->key);
        if (user != NULL) {
            snprintf(user->goal, NAME_LEN, "%s", rec->prev_goal);
            user->level = rec->prev_level;
            user->equip_mask = rec->prev_mask;
            user->max_duration = rec->prev_duration;
        }
        snprintf(buf, cap, "OK UNDO USR %s", rec->key);
        return;
    }
    User *user = find_user(state, rec->key);
    if (user != NULL && user->session_count > 0) {
        Session *session = &user->sessions[user->session_count - 1];
        user->total_min -= session->minutes;
        user->total_cal -= session->calories;
        user->session_count -= 1;
    }
    snprintf(buf, cap, "OK UNDO LOG %s", rec->key);
}

void cmd_undo(AppState *state, const Tokens *args, Lines *out) {
    if (args->count != 1) {
        lines_add(out, "ERR ARG");
        return;
    }
    if (state->undo_count == 0) {
        lines_add(out, "ERR EMPTY");
        return;
    }
    state->undo_count -= 1;
    char buf[LINE_LEN];
    revert(state, &state->undo[state->undo_count], buf, LINE_LEN);
    lines_add(out, buf);
}
