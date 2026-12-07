#include "app.hpp"

using namespace std;

ll truncDiv(ll num, ll den) {
    if (den <= 0) {
        return 0;
    }
    if (num >= 0) {
        return num / den;
    }
    return -((-num) / den);
}

ll tickRevenue(const State &state) {
    ll demandBp = 20000 - state.priceBp;
    ll scaled = state.baseRev * demandBp / 10000;
    ll factor = 10000 + 500 * state.levels[1] + 400 * state.levels[3];
    return scaled * factor / 10000;
}

ll tickOpex(const State &state) {
    ll raw = 10000 - 600 * state.levels[2] - 300 * state.levels[0];
    ll costFactor = raw > 2000 ? raw : 2000;
    return state.baseOpex * costFactor / 10000;
}

vector<string> doInit(const vector<string> &tokens, State &state) {
    if (tokens.size() != 4) {
        return vector<string>{"ERR SYNTAX"};
    }
    ll values[3] = {0, 0, 0};
    for (int i = 0; i < 3; i += 1) {
        if (!parseNonneg(tokens[i + 1], values[i])) {
            return vector<string>{"ERR ARG"};
        }
        if (values[i] > MAX_MONEY) {
            return vector<string>{"ERR RANGE"};
        }
    }
    State fresh = newState();
    fresh.initialized = true;
    fresh.cash = values[0];
    fresh.baseRev = values[1];
    fresh.baseOpex = values[2];
    state = fresh;
    return vector<string>{"OK INIT " + to_string(values[0])};
}

vector<string> doStep(const vector<string> &tokens, State &state) {
    if (tokens.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    ll count = 0;
    if (!parseNonneg(tokens[1], count)) {
        return vector<string>{"ERR ARG"};
    }
    if (count < 1 || count > 60) {
        return vector<string>{"ERR RANGE"};
    }
    if (!state.initialized) {
        return vector<string>{"ERR NO_INIT"};
    }
    if (state.ticks + count > TICK_BUDGET) {
        return vector<string>{"ERR CAP"};
    }
    ll revenue = tickRevenue(state);
    ll opex = tickOpex(state);
    ll net = revenue - opex;
    ll delta = net * count;
    if (state.cash + delta < 0) {
        return vector<string>{"ERR INSOLVENT"};
    }
    if (state.ticks == 0) {
        state.best = net;
        state.worst = net;
    } else {
        if (net > state.best) {
            state.best = net;
        }
        if (net < state.worst) {
            state.worst = net;
        }
    }
    ll index = 0;
    while (index < count) {
        state.nets.push_back(net);
        index += 1;
    }
    state.ticks += count;
    state.totalRev += revenue * count;
    state.totalOpex += opex * count;
    state.cash += delta;
    return vector<string>{"OK STEP " + to_string(count) + " " + to_string(revenue * count) + " " + to_string(opex * count) + " " + to_string(delta)};
}

vector<string> doInvest(const vector<string> &tokens, State &state) {
    if (tokens.size() != 3) {
        return vector<string>{"ERR SYNTAX"};
    }
    string dept = upperOf(tokens[1]);
    int code = deptCode(dept);
    if (code < 0) {
        return vector<string>{"ERR ARG"};
    }
    ll amount = 0;
    if (!parseNonneg(tokens[2], amount)) {
        return vector<string>{"ERR ARG"};
    }
    if (amount > MAX_MONEY) {
        return vector<string>{"ERR RANGE"};
    }
    if (amount < 10000) {
        return vector<string>{"ERR RANGE"};
    }
    if (!state.initialized) {
        return vector<string>{"ERR NO_INIT"};
    }
    if (amount > state.cash) {
        return vector<string>{"ERR NO_FUNDS"};
    }
    state.cash -= amount;
    state.deptInvest[code] += amount;
    state.invested += amount;
    ll level = levelFor(state.deptInvest[code]);
    state.levels[code] = level;
    return vector<string>{"OK INVEST " + dept + " " + to_string(level) + " " + to_string(state.deptInvest[code]) + " " + to_string(state.cash)};
}

vector<string> doPrice(const vector<string> &tokens, State &state) {
    if (tokens.size() != 2) {
        return vector<string>{"ERR SYNTAX"};
    }
    ll price = 0;
    if (!parseNonneg(tokens[1], price)) {
        return vector<string>{"ERR ARG"};
    }
    if (price < 5000 || price > 15000) {
        return vector<string>{"ERR RANGE"};
    }
    if (!state.initialized) {
        return vector<string>{"ERR NO_INIT"};
    }
    state.priceBp = price;
    return vector<string>{"OK PRICE " + to_string(price)};
}
