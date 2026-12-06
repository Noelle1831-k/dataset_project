#include "app.hpp"

#include <iostream>

using namespace std;

string op_init(Context &ctx, const vector<string> &args) {
    if (args.size() != 3) {
        return fail("ARGS");
    }
    int width = 0;
    int height = 0;
    int fuel = 0;
    bool ok = parse_sector(args[0], width);
    ok = ok && parse_sector(args[1], height);
    ok = ok && bounded_uint(args[2], 0, FUEL_CAP, fuel);
    if (!ok) {
        return fail("DOMAIN");
    }
    ctx.state = init_state(width, height, fuel);
    history_clear(ctx.hist);
    ctx.ready = true;
    return "OK INIT " + to_string(width) + " " + to_string(height);
}

pair<string, bool> dispatch(Context &ctx, const vector<string> &tokens) {
    string cmd = upper_text(tokens[0]);
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "INIT") {
        return pair<string, bool>(op_init(ctx, args), false);
    }
    if (cmd == "QUIT") {
        return pair<string, bool>("", true);
    }
    if (!ctx.ready) {
        return pair<string, bool>(fail("NO_INIT"), false);
    }
    State &state = ctx.state;
    if (cmd == "SPAWN") {
        return pair<string, bool>(op_spawn(state, ctx.hist, args), false);
    }
    if (cmd == "MOVE") {
        return pair<string, bool>(op_move(state, ctx.hist, args), false);
    }
    if (cmd == "FIRE") {
        return pair<string, bool>(op_fire(state, ctx.hist, args), false);
    }
    if (cmd == "UPGRADE") {
        return pair<string, bool>(op_upgrade(state, ctx.hist, args), false);
    }
    if (cmd == "UNDO") {
        return pair<string, bool>(history_undo(ctx.hist, state), false);
    }
    if (cmd == "QUERY") {
        return pair<string, bool>(op_query(state, args), false);
    }
    if (cmd == "RANK") {
        return pair<string, bool>(op_rank(state, args), false);
    }
    if (cmd == "STATS") {
        return pair<string, bool>(op_stats(state), false);
    }
    if (cmd == "STATE") {
        return pair<string, bool>(op_state(state), false);
    }
    return pair<string, bool>(fail("UNKNOWN"), false);
}

int main(void) {
    Context ctx;
    ctx.ready = false;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        pair<string, bool> result = dispatch(ctx, tokens);
        if (result.second) {
            break;
        }
        if (!result.first.empty()) {
            cout << result.first << "\n";
        }
    }
    return 0;
}
