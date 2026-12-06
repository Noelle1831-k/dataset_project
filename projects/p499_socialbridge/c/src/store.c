#include "app.h"

void init_state(State *state) {
    state->profile_count = 0;
    state->request_count = 0;
    state->message_count = 0;
    state->next_request = 1;
    state->next_message = 1;
}

bool add_profile(State *state, const char *id, const char *role,
                 const char *field, int score, int cap) {
    Profile *profile = NULL;
    if (state->profile_count >= MAX_PROFILES) {
        return false;
    }
    profile = &state->profiles[state->profile_count];
    set_text(profile->id, ID_LEN, id);
    set_text(profile->role, ROLE_LEN, role);
    set_text(profile->field, FIELD_LEN, field);
    profile->score = score;
    profile->cap = cap;
    state->profile_count += 1;
    return true;
}

Profile *find_profile(State *state, const char *id) {
    int i = 0;
    while (i < state->profile_count) {
        if (strcmp(state->profiles[i].id, id) == 0) {
            return &state->profiles[i];
        }
        i += 1;
    }
    return NULL;
}

bool remove_profile(State *state, const char *id) {
    int i = 0;
    int j = 0;
    while (i < state->profile_count) {
        if (strcmp(state->profiles[i].id, id) == 0) {
            for (j = i; j + 1 < state->profile_count; j += 1) {
                state->profiles[j] = state->profiles[j + 1];
            }
            state->profile_count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

bool add_request(State *state, const char *student, const char *pro,
                 char *rid_out) {
    Request *req = NULL;
    if (state->request_count >= MAX_REQUESTS) {
        return false;
    }
    req = &state->requests[state->request_count];
    snprintf(req->rid, ID_LEN, "r%d", state->next_request);
    set_text(rid_out, ID_LEN, req->rid);
    state->next_request += 1;
    set_text(req->student, ID_LEN, student);
    set_text(req->pro, ID_LEN, pro);
    set_text(req->status, STATUS_LEN, "pending");
    state->request_count += 1;
    return true;
}

Request *find_request(State *state, const char *rid) {
    int i = 0;
    while (i < state->request_count) {
        if (strcmp(state->requests[i].rid, rid) == 0) {
            return &state->requests[i];
        }
        i += 1;
    }
    return NULL;
}

Request *find_pair_request(State *state, const char *left, const char *right) {
    int i = 0;
    while (i < state->request_count) {
        Request *req = &state->requests[i];
        if (strcmp(req->student, left) == 0 && strcmp(req->pro, right) == 0) {
            return req;
        }
        if (strcmp(req->student, right) == 0 && strcmp(req->pro, left) == 0) {
            return req;
        }
        i += 1;
    }
    return NULL;
}

bool remove_request(State *state, const char *rid) {
    int i = 0;
    int j = 0;
    while (i < state->request_count) {
        if (strcmp(state->requests[i].rid, rid) == 0) {
            for (j = i; j + 1 < state->request_count; j += 1) {
                state->requests[j] = state->requests[j + 1];
            }
            state->request_count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

int accepted_for(State *state, const char *id) {
    int count = 0;
    int i = 0;
    while (i < state->request_count) {
        Request *req = &state->requests[i];
        if (strcmp(req->status, "accepted") == 0 &&
            (strcmp(req->student, id) == 0 || strcmp(req->pro, id) == 0)) {
            count += 1;
        }
        i += 1;
    }
    return count;
}

int accepted_for_pro(State *state, const char *pro_id) {
    int count = 0;
    int i = 0;
    while (i < state->request_count) {
        if (strcmp(state->requests[i].status, "accepted") == 0 &&
            strcmp(state->requests[i].pro, pro_id) == 0) {
            count += 1;
        }
        i += 1;
    }
    return count;
}

bool has_reference(State *state, const char *id) {
    int i = 0;
    while (i < state->request_count) {
        if (strcmp(state->requests[i].student, id) == 0 ||
            strcmp(state->requests[i].pro, id) == 0) {
            return true;
        }
        i += 1;
    }
    i = 0;
    while (i < state->message_count) {
        if (strcmp(state->messages[i].sender, id) == 0 ||
            strcmp(state->messages[i].receiver, id) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}

int add_message(State *state, const char *sender, const char *receiver,
                const char *text) {
    Message *msg = NULL;
    int seq = 0;
    if (state->message_count >= MAX_MESSAGES) {
        return 0;
    }
    seq = state->next_message;
    state->next_message += 1;
    msg = &state->messages[state->message_count];
    msg->seq = seq;
    set_text(msg->sender, ID_LEN, sender);
    set_text(msg->receiver, ID_LEN, receiver);
    set_text(msg->text, TEXT_LEN, text);
    state->message_count += 1;
    return seq;
}

bool remove_message(State *state, int seq) {
    int i = 0;
    int j = 0;
    while (i < state->message_count) {
        if (state->messages[i].seq == seq) {
            for (j = i; j + 1 < state->message_count; j += 1) {
                state->messages[j] = state->messages[j + 1];
            }
            state->message_count -= 1;
            return true;
        }
        i += 1;
    }
    return false;
}

bool accepted_pair(State *state, const char *left, const char *right) {
    int i = 0;
    while (i < state->request_count) {
        Request *req = &state->requests[i];
        if (strcmp(req->status, "accepted") != 0) {
            i += 1;
            continue;
        }
        if (strcmp(req->student, left) == 0 && strcmp(req->pro, right) == 0) {
            return true;
        }
        if (strcmp(req->student, right) == 0 && strcmp(req->pro, left) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}
