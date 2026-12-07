#include "app.hpp"

using namespace std;

static const char *const DEPT_NAMES[DEPT_COUNT] = {"HR", "MARKETING", "OPS", "RND"};

const char *deptName(int code) {
    if (code < 0 || code >= DEPT_COUNT) {
        return "?";
    }
    return DEPT_NAMES[code];
}

int deptCode(const string &name) {
    for (int i = 0; i < DEPT_COUNT; i += 1) {
        if (name == DEPT_NAMES[i]) {
            return i;
        }
    }
    return -1;
}

State newState() {
    State state;
    state.initialized = false;
    state.cash = 0;
    state.baseRev = 0;
    state.baseOpex = 0;
    state.priceBp = BASE_PRICE;
    state.ticks = 0;
    state.totalRev = 0;
    state.totalOpex = 0;
    state.invested = 0;
    state.best = 0;
    state.worst = 0;
    for (int i = 0; i < DEPT_COUNT; i += 1) {
        state.levels[i] = 0;
        state.deptInvest[i] = 0;
    }
    return state;
}

ll levelFor(ll amount) {
    ll level = amount / LEVEL_STEP;
    if (level > LEVEL_CAP) {
        return LEVEL_CAP;
    }
    return level;
}

State snapshot(const State &state) {
    return state;
}

void restore(State &state, const State &saved) {
    state = saved;
}
