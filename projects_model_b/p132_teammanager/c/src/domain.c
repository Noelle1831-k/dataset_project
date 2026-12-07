#include "common.h"

const char *dom_status_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_DUP_ID: return "DUP_ID";
        case ST_WAGE_CAP: return "WAGE_CAP";
        case ST_BUDGET: return "BUDGET";
        case ST_EMPTY: return "EMPTY";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_NO_INIT: return "NO_INIT";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN_CMD";
        case ST_OK: break;
    }
    return "OK";
}

bool dom_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

bool dom_choice(const char *text, const char *const choices[], size_t count,
                char *chosen, size_t capacity) {
    char candidate[32];
    strncpy(candidate, text, sizeof(candidate) - 1);
    candidate[sizeof(candidate) - 1] = '\0';
    lex_upper(candidate);
    for (size_t index = 0; index < count; ++index) {
        if (strcmp(candidate, choices[index]) == 0) {
            strncpy(chosen, candidate, capacity - 1);
            chosen[capacity - 1] = '\0';
            return true;
        }
    }
    return false;
}

void dom_reset_state(GameState *state, int64_t budget, int64_t wage_cap) {
    memset(state, 0, sizeof(*state));
    state->initialized = true;
    state->budget = budget;
    state->wage_cap = wage_cap;
    reg_clear(&state->registry);
}

void dom_clone_state(GameState *destination, const GameState *source) {
    memcpy(destination, source, sizeof(*destination));
}

void dom_make_player(Player *player, const char *id, const char *role,
                     int64_t rating, int64_t wage, int64_t form) {
    memset(player, 0, sizeof(*player));
    strncpy(player->id, id, TM_ID_CAP - 1);
    player->id[TM_ID_CAP - 1] = '\0';
    strncpy(player->role, role, TM_ROLE_CAP - 1);
    player->role[TM_ROLE_CAP - 1] = '\0';
    player->rating = rating;
    player->wage = wage;
    player->form = form;
    player->trainings = 0;
}

const char *dom_match_outcome(int64_t margin, int64_t *reward, int64_t *points) {
    if (margin >= 8) {
        *reward = 3000;
        *points = 3;
        return "WIN";
    }
    if (margin >= -8) {
        *reward = 1000;
        *points = 1;
        return "DRAW";
    }
    *reward = 0;
    *points = 0;
    return "LOSS";
}
