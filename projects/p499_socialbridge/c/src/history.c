#include "app.h"

static Action *push_record(History *history, const char *kind, const char *ident) {
    Action *action = NULL;
    if (history->count >= MAX_HISTORY) {
        memmove(&history->items[0], &history->items[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(Action));
        history->count = MAX_HISTORY - 1;
    }
    action = &history->items[history->count];
    memset(action, 0, sizeof(Action));
    set_text(action->kind, KIND_LEN, kind);
    set_text(action->ident, ID_LEN, ident);
    history->count += 1;
    return action;
}

void init_history(History *history) {
    history->count = 0;
}

void record_add_profile(History *history, const char *id) {
    push_record(history, "add_profile", id);
}

void record_update_profile(History *history, const char *id,
                           const char *field, int score, int cap) {
    Action *action = push_record(history, "update_profile", id);
    set_text(action->old_field, FIELD_LEN, field);
    action->old_score = score;
    action->old_cap = cap;
}

void record_delete_profile(History *history, const Profile *profile) {
    Action *action = push_record(history, "delete_profile", profile->id);
    set_text(action->old_field, FIELD_LEN, profile->field);
    set_text(action->old_role, ROLE_LEN, profile->role);
    action->old_score = profile->score;
    action->old_cap = profile->cap;
}

void record_new_request(History *history, const char *rid) {
    push_record(history, "new_request", rid);
}

void record_response(History *history, const char *rid) {
    push_record(history, "response", rid);
}

void record_message(History *history, int seq) {
    Action *action = push_record(history, "message", "");
    action->seq = seq;
}

void apply_inverse(State *state, const Action *action) {
    if (strcmp(action->kind, "add_profile") == 0) {
        remove_profile(state, action->ident);
    } else if (strcmp(action->kind, "update_profile") == 0) {
        Profile *profile = find_profile(state, action->ident);
        if (profile != NULL) {
            set_text(profile->field, FIELD_LEN, action->old_field);
            profile->score = action->old_score;
            profile->cap = action->old_cap;
        }
    } else if (strcmp(action->kind, "delete_profile") == 0) {
        add_profile(state, action->ident, action->old_role,
                    action->old_field, action->old_score, action->old_cap);
    } else if (strcmp(action->kind, "new_request") == 0) {
        remove_request(state, action->ident);
    } else if (strcmp(action->kind, "response") == 0) {
        Request *req = find_request(state, action->ident);
        if (req != NULL) {
            set_text(req->status, STATUS_LEN, "pending");
        }
    } else if (strcmp(action->kind, "message") == 0) {
        remove_message(state, action->seq);
    }
}

int undo_history(State *state, History *history, int amount) {
    int actual = 0;
    while (actual < amount && history->count > 0) {
        history->count -= 1;
        apply_inverse(state, &history->items[history->count]);
        actual += 1;
    }
    return actual;
}
