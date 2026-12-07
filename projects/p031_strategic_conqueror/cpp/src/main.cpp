#include "app.hpp"

static vector<string> run_command(World &world, History &hist, const vector<string> &tokens) {
    string cmd = to_upper(tokens[0]);
    vector<string> args;
    for (size_t i = 1; i < tokens.size(); i += 1) {
        args.push_back(tokens[i]);
    }
    vector<string> out;
    if (cmd == "INIT") {
        out.push_back(do_init(world, hist, args));
        return out;
    }
    if (cmd == "RECRUIT") {
        out.push_back(do_recruit(world, hist, args));
        return out;
    }
    if (cmd == "MOVE") {
        out.push_back(do_move(world, hist, args));
        return out;
    }
    if (cmd == "ATTACK") {
        out.push_back(do_attack(world, hist, args));
        return out;
    }
    if (cmd == "UNDO") {
        if (args.size() != 0) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (hist.is_empty()) {
            out.push_back("ERR EMPTY");
            return out;
        }
        string name = hist.undo(world);
        if (name == "") {
            out.push_back("ERR EMPTY");
        } else {
            out.push_back("OK UNDO " + name);
        }
        return out;
    }
    if (cmd == "STATE") {
        out.push_back(do_state(world, args));
        return out;
    }
    if (cmd == "QUERY") {
        out.push_back(do_query(world, args));
        return out;
    }
    if (cmd == "STATS") {
        if (args.size() != 0) {
            out.push_back("ERR ARGS");
            return out;
        }
        return do_stats(world);
    }
    out.push_back("ERR CMD");
    return out;
}

static bool process_line(World &world, History &hist, const string &line) {
    vector<string> tokens = tokenize(line);
    if (tokens.size() == 0) {
        return true;
    }
    if (to_upper(tokens[0]) == "QUIT") {
        return false;
    }
    vector<string> outs = run_command(world, hist, tokens);
    for (size_t i = 0; i < outs.size(); i += 1) {
        cout << outs[i] << "\n";
    }
    return true;
}

int run_engine() {
    World world;
    History hist;
    string line;
    while (getline(cin, line)) {
        if (!process_line(world, hist, line)) {
            break;
        }
    }
    return 0;
}

int main(void) {
    return run_engine();
}
