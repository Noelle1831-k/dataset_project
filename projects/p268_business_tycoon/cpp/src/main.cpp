#include "app.hpp"

#include <iostream>

using namespace std;

static vector<string> initCompany(State &state, History &history, const vector<string> &toks) {
    need(toks, 3);
    ll cash = inRange(argInt(toks, 1), 0, 1000000000000LL);
    ll capacity = inRange(argInt(toks, 2), 0, 100000LL);
    state.reset(cash, capacity);
    history.clear();
    return {"OK INIT " + to_string(cash) + " " + to_string(capacity)};
}

static bool isMutating(const string &name) {
    return name == "HIRE" || name == "FIRE" || name == "RAISE" || name == "BUY" ||
           name == "PRICE" || name == "SELL" || name == "MARKET" || name == "STEP";
}

static vector<string> dispatch(State &state, History &history, const vector<string> &toks,
                               bool &quit) {
    string name = toks[0];
    for (size_t i = 0; i < name.size(); i++) {
        if (name[i] >= 'a' && name[i] <= 'z') {
            name[i] = (char)(name[i] - 32);
        }
    }
    if (name == "INIT") {
        return initCompany(state, history, toks);
    }
    if (name == "QUIT") {
        need(toks, 1);
        quit = true;
        return vector<string>();
    }
    if (name == "UNDO") {
        if (!state.initialized) {
            throw Err("STATE");
        }
        return undo(state, history, toks);
    }
    if (name == "TOP") {
        if (!state.initialized) {
            throw Err("STATE");
        }
        return rankTop(state, toks);
    }
    if (name == "QUERY") {
        if (!state.initialized) {
            throw Err("STATE");
        }
        return query(state, toks);
    }
    if (name == "STATE") {
        if (!state.initialized) {
            throw Err("STATE");
        }
        return stateLine(state, toks);
    }
    if (name == "STATS") {
        if (!state.initialized) {
            throw Err("STATE");
        }
        return statsLine(state, toks);
    }
    if (!isMutating(name)) {
        throw Err("UNKNOWN");
    }
    if (!state.initialized) {
        throw Err("STATE");
    }
    history.push(state);
    try {
        if (name == "HIRE") {
            return hire(state, toks);
        }
        if (name == "FIRE") {
            return fire(state, toks);
        }
        if (name == "RAISE") {
            return payraise(state, toks);
        }
        if (name == "BUY") {
            return buy(state, toks);
        }
        if (name == "PRICE") {
            return price(state, toks);
        }
        if (name == "SELL") {
            return sell(state, toks);
        }
        if (name == "MARKET") {
            return market(state, toks);
        }
        return step(state, toks);
    } catch (const Err &err) {
        State discarded;
        history.pop(discarded);
        throw err;
    }
}

int main(void) {
    State state;
    History history;
    string line;
    bool quit = false;
    while (!quit && getline(cin, line)) {
        vector<string> toks = tokens(line);
        if (toks.empty()) {
            continue;
        }
        vector<string> out;
        try {
            out = dispatch(state, history, toks, quit);
        } catch (const Err &err) {
            out = {"ERR " + err.code};
        } catch (...) {
            out = {"ERR INTERNAL"};
        }
        for (size_t i = 0; i < out.size(); i++) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
