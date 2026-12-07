#include "app.h"

void init_state(State *state) {
    memset(state, 0, sizeof(State));
}

Challenge *find_challenge(State *state, const char *cid) {
    for (int i = 0; i < state->count; i += 1) {
        if (strcmp(state->challenges[i].id, cid) == 0) {
            return &state->challenges[i];
        }
    }
    return NULL;
}

int find_mission_index(const Challenge *challenge, const char *mid) {
    for (int i = 0; i < challenge->mission_count; i += 1) {
        if (strcmp(challenge->missions[i].id, mid) == 0) {
            return i;
        }
    }
    return -1;
}

int find_play_index(const Challenge *challenge, const char *pid) {
    for (int i = 0; i < challenge->play_count; i += 1) {
        if (strcmp(challenge->plays[i].pid, pid) == 0) {
            return i;
        }
    }
    return -1;
}

int play_count(const Challenge *challenge) {
    return challenge->play_count;
}

ErrorCode add_challenge(State *state, const char *cid, Challenge **out) {
    if (state->count >= MAX_CHALLENGES) {
        return ERR_CAPACITY;
    }
    if (find_challenge(state, cid) != NULL) {
        return ERR_DUP_ID;
    }
    Challenge *challenge = &state->challenges[state->count];
    memset(challenge, 0, sizeof(Challenge));
    snprintf(challenge->id, ID_MAX, "%s", cid);
    state->count += 1;
    *out = challenge;
    return ERR_NONE;
}

ErrorCode add_mission(Challenge *challenge, const char *mid, int points,
    int cost, int required) {
    if (challenge->mission_count >= MAX_MISSIONS) {
        return ERR_CAPACITY;
    }
    if (find_mission_index(challenge, mid) >= 0) {
        return ERR_DUP_MISSION;
    }
    int index = challenge->mission_count;
    snprintf(challenge->missions[index].id, ID_MAX, "%s", mid);
    challenge->missions[index].points = points;
    challenge->missions[index].cost = cost;
    challenge->missions[index].required = required;
    snprintf(challenge->mission_order[index], ID_MAX, "%s", mid);
    challenge->mission_count += 1;
    return ERR_NONE;
}

ErrorCode add_play(Challenge *challenge, const Play *play) {
    if (challenge->play_count >= MAX_PLAYS) {
        return ERR_CAPACITY;
    }
    if (find_play_index(challenge, play->pid) >= 0) {
        return ERR_DUP_PLAYER;
    }
    int index = challenge->play_count;
    challenge->plays[index] = *play;
    snprintf(challenge->play_order[index], ID_MAX, "%s", play->pid);
    challenge->play_count += 1;
    return ERR_NONE;
}

void remove_challenge(State *state, const char *cid) {
    for (int i = 0; i < state->count; i += 1) {
        if (strcmp(state->challenges[i].id, cid) == 0) {
            for (int j = i; j + 1 < state->count; j += 1) {
                state->challenges[j] = state->challenges[j + 1];
            }
            state->count -= 1;
            return;
        }
    }
}

void remove_mission(Challenge *challenge, const char *mid) {
    int index = find_mission_index(challenge, mid);
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < challenge->mission_count; i += 1) {
        challenge->missions[i] = challenge->missions[i + 1];
        snprintf(challenge->mission_order[i], ID_MAX, "%s", challenge->mission_order[i + 1]);
    }
    challenge->mission_count -= 1;
}

void remove_play(Challenge *challenge, const char *pid) {
    int index = find_play_index(challenge, pid);
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < challenge->play_count; i += 1) {
        challenge->plays[i] = challenge->plays[i + 1];
        snprintf(challenge->play_order[i], ID_MAX, "%s", challenge->play_order[i + 1]);
    }
    challenge->play_count -= 1;
}
