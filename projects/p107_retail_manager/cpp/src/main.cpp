#include "app.hpp"

using namespace std;

static void fail(const string &code) {
    cout << "ERR " << code << "\n";
}

static long long parse_or(const string &token, long long fallback) {
    long long value = 0;
    if (!parse_int(token, value)) {
        return fallback;
    }
    return value;
}

static void cmd_init(GameState &state, History &hist, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return fail("SYNTAX");
    }
    long long cash = parse_or(tokens[1], -1);
    long long capacity = parse_or(tokens[2], -1);
    if (!in_range(cash, 0, MAX_CASH)) {
        return fail("ARG");
    }
    if (!in_range(capacity, 1, MAX_CAPACITY)) {
        return fail("ARG");
    }
    state.reset(cash, capacity);
    hist.clear();
    cout << "OK INIT day=0 cash=" << cash << " capacity=" << capacity << "\n";
}

static void cmd_stock(GameState &state, History &hist, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        return fail("SYNTAX");
    }
    long long qty = parse_or(tokens[2], -1);
    long long cost = parse_or(tokens[3], -1);
    Snapshot snap = snapshot(state);
    string code = stock(state, tokens[1], qty, cost);
    if (!code.empty()) {
        return fail(code);
    }
    hist.push(snap);
    Sku *sku = find_sku(state, tokens[1]);
    cout << "OK STOCK " << sku->id << " qty=" << sku->qty << " cost=" << sku->cost;
    cout << " cash=" << state.cash << "\n";
}

static void cmd_price(GameState &state, History &hist, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return fail("SYNTAX");
    }
    long long price = parse_or(tokens[2], -1);
    Snapshot snap = snapshot(state);
    string code = set_price(state, tokens[1], price);
    if (!code.empty()) {
        return fail(code);
    }
    hist.push(snap);
    cout << "OK PRICE " << tokens[1] << " price=" << price << "\n";
}

static void cmd_staff(GameState &state, History &hist, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return fail("SYNTAX");
    }
    long long wage = parse_or(tokens[2], -1);
    Snapshot snap = snapshot(state);
    string code = staff(state, tokens[1], wage);
    if (!code.empty()) {
        return fail(code);
    }
    hist.push(snap);
    if (wage == 0) {
        cout << "OK FIRE " << tokens[1] << " staff=" << staff_count(state) << "\n";
    } else {
        cout << "OK STAFF " << tokens[1] << " wage=" << wage << "\n";
    }
}

static void cmd_step(GameState &state, History &hist, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        return fail("SYNTAX");
    }
    long long days = parse_or(tokens[1], -1);
    if (!in_range(days, 1, MAX_DAYS)) {
        return fail("ARG");
    }
    if (!state.ready) {
        return fail("STATE");
    }
    if (state.cash < 0) {
        return fail("BANKRUPT");
    }
    Snapshot snap = snapshot(state);
    string code = advance(state, days);
    if (!code.empty()) {
        return fail(code);
    }
    hist.push(snap);
    long long net = state.revenue - state.cogs - state.wages;
    cout << "OK STEP days=" << days << " day=" << state.day << " cash=" << state.cash;
    cout << " revenue=" << state.revenue << " profit=" << net << "\n";
}

static void cmd_undo(GameState &state, History &hist) {
    if (!hist.undo(state)) {
        return fail("NO_UNDO");
    }
    cout << "OK UNDO day=" << state.day << " cash=" << state.cash << "\n";
}

static void cmd_report(const GameState &state, const vector<string> &tokens) {
    if (tokens.size() < 2) {
        return fail("SYNTAX");
    }
    string mode = upper_copy(tokens[1]);
    if (mode == "STATE") {
        if (tokens.size() != 2) {
            return fail("SYNTAX");
        }
        vector<string> lines = state_report(state);
        for (std::size_t i = 0; i < lines.size(); ++i) {
            cout << lines[i] << "\n";
        }
    } else if (mode == "LIST") {
        if (tokens.size() != 2) {
            return fail("SYNTAX");
        }
        vector<string> lines = sku_list(state);
        for (std::size_t i = 0; i < lines.size(); ++i) {
            cout << lines[i] << "\n";
        }
    } else if (mode == "QUERY") {
        if (tokens.size() != 3) {
            return fail("SYNTAX");
        }
        string line;
        if (!query_sku(state, tokens[2], line)) {
            return fail("NO_SKU");
        }
        cout << line << "\n";
    } else if (mode == "RANK") {
        if (tokens.size() != 3) {
            return fail("SYNTAX");
        }
        long long k = parse_or(tokens[2], -1);
        if (!in_range(k, 1, MAX_RANK)) {
            return fail("ARG");
        }
        vector<string> lines = rank_skus(state, k);
        for (std::size_t i = 0; i < lines.size(); ++i) {
            cout << lines[i] << "\n";
        }
    } else if (mode == "STATS") {
        if (tokens.size() != 2) {
            return fail("SYNTAX");
        }
        cout << stats(state) << "\n";
    } else {
        fail("SYNTAX");
    }
}

static int run() {
    GameState state;
    History hist;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string verb = upper_copy(tokens[0]);
        if (verb == "QUIT") {
            return 0;
        }
        if (verb == "INIT") {
            cmd_init(state, hist, tokens);
        } else if (!state.ready) {
            fail("STATE");
        } else if (verb == "STOCK") {
            cmd_stock(state, hist, tokens);
        } else if (verb == "PRICE") {
            cmd_price(state, hist, tokens);
        } else if (verb == "STAFF") {
            cmd_staff(state, hist, tokens);
        } else if (verb == "STEP") {
            cmd_step(state, hist, tokens);
        } else if (verb == "UNDO") {
            if (tokens.size() != 1) {
                fail("SYNTAX");
            } else {
                cmd_undo(state, hist);
            }
        } else if (verb == "REPORT") {
            cmd_report(state, tokens);
        } else {
            fail("SYNTAX");
        }
    }
    return 0;
}

int main(void) {
    return run();
}
