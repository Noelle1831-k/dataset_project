#include "app.hpp"

#include <iostream>

using namespace std;

static const int MIN_SIDE = 2;
static const int MAX_SIDE = 64;

void handle_init(Arena *&arena, const vector<string> &args, vector<string> &out) {
    if (args.size() != 1) {
        out.push_back("ERR BAD_ARGS");
        return;
    }
    int n = 0;
    if (!parse_int(args[0], n)) {
        out.push_back("ERR BAD_ARGS");
        return;
    }
    if (n < MIN_SIDE || n > MAX_SIDE) {
        out.push_back("ERR RANGE");
        return;
    }
    delete arena;
    arena = new Arena(make_arena(n));
    out.push_back("OK INIT " + to_string(n));
}

static string state_line(const Arena &a) {
    return "STATE " + to_string(a.n) + " " + to_string(a.zw) + " " + to_string(a.zh) +
        " " + to_string(count_alive(a)) + " " + to_string(a.kills) + " " +
        to_string(history_depth(a));
}

void route(Arena *&arena, const string &name, const vector<string> &args,
    vector<string> &out) {
    if (name == "INIT") {
        handle_init(arena, args, out);
        return;
    }
    if (name == "SPAWN") {
        out.push_back(do_spawn(arena, args));
        return;
    }
    if (name == "LOOT") {
        out.push_back(do_loot(arena, args));
        return;
    }
    if (name == "MOVE") {
        out.push_back(do_move(arena, args));
        return;
    }
    if (name == "ZONE") {
        out.push_back(do_zone(arena, args));
        return;
    }
    if (name == "ATTACK") {
        out.push_back(do_attack(arena, args));
        return;
    }
    if (name == "SQUAD") {
        out.push_back(do_squad(arena, args));
        return;
    }
    if (name == "UNDO") {
        out.push_back(do_undo(arena, args));
        return;
    }
    if (name == "RANK") {
        vector<string> lines = do_rank(arena, args);
        for (size_t i = 0; i < lines.size(); ++i) {
            out.push_back(lines[i]);
        }
        return;
    }
    if (name == "STATE") {
        if (arena == NULL) {
            out.push_back("ERR NO_INIT");
            return;
        }
        if (!args.empty()) {
            out.push_back("ERR BAD_ARGS");
            return;
        }
        out.push_back(state_line(*arena));
        return;
    }
    if (name == "STATS") {
        if (arena == NULL) {
            out.push_back("ERR NO_INIT");
            return;
        }
        if (!args.empty()) {
            out.push_back("ERR BAD_ARGS");
            return;
        }
        vector<string> lines = stats_report(arena);
        for (size_t i = 0; i < lines.size(); ++i) {
            out.push_back(lines[i]);
        }
        return;
    }
    out.push_back("ERR UNKNOWN");
}

int main(void) {
    Arena *arena = NULL;
    vector<string> out;
    string line;
    while (getline(cin, line)) {
        vector<string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        string name = to_upper(toks[0]);
        vector<string> args;
        for (size_t i = 1; i < toks.size(); ++i) {
            args.push_back(toks[i]);
        }
        if (name == "QUIT" || name == "EOF") {
            break;
        }
        route(arena, name, args, out);
    }
    for (size_t i = 0; i < out.size(); ++i) {
        cout << out[i] << "\n";
    }
    delete arena;
    return 0;
}
