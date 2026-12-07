#include "app.h"

static const char *const DEPT_NAMES[DEPT_COUNT] = {"HR", "MARKETING", "OPS", "RND"};

const char *dept_name(int code) {
    if (code < 0 || code >= DEPT_COUNT) {
        return "?";
    }
    return DEPT_NAMES[code];
}

int dept_code(const char *name) {
    int code = 0;
    while (code < DEPT_COUNT) {
        if (strcmp(name, DEPT_NAMES[code]) == 0) {
            return code;
        }
        code += 1;
    }
    return -1;
}

void new_state(State *state) {
    memset(state, 0, sizeof(State));
    state->initialized = 0;
    state->price_bp = BASE_PRICE;
    int code = 0;
    while (code < DEPT_COUNT) {
        state->levels[code] = 0;
        state->dept_invest[code] = 0;
        code += 1;
    }
    state->net_count = 0;
}

ll level_for(ll amount) {
    ll level = amount / LEVEL_STEP;
    if (level > LEVEL_CAP) {
        return (ll)LEVEL_CAP;
    }
    return level;
}

void copy_state(State *dst, const State *src) {
    *dst = *src;
}
