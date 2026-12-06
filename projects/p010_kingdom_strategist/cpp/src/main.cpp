#include "app.hpp"

#include <iostream>

using namespace std;

static bool is_known(const string &command) {
    const char *known[8] = {"INIT", "BUILD", "TRAIN", "TURN", "MARCH", "UNDO", "RANK", "STATS"};
    for (int index = 0; index < 8; index += 1) {
        if (command == known[index]) {
            return true;
        }
    }
    return false;
}

static bool bounded(const string &text, int low, int high, int &value,
                    const char *&error) {
    int parsed = 0;
    if (!parse_int(text, parsed)) {
        error = "SYNTAX";
        return false;
    }
    if (parsed < low || parsed > high) {
        error = "ARGS";
        return false;
    }
    value = parsed;
    error = nullptr;
    return true;
}

static void handle_init(App &app, const vector<string> &tokens) {
    if (tokens.size() != 5) {
        cout << "ERR SYNTAX\n";
        return;
    }
    int values[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; index += 1) {
        int parsed = 0;
        if (!parse_int(tokens[index + 1], parsed)) {
            cout << "ERR SYNTAX\n";
            return;
        }
        if (parsed < 0 || parsed > 1000000) {
            cout << "ERR ARGS\n";
            return;
        }
        values[index] = parsed;
    }
    reset_world(app, values[0], values[1], values[2], values[3]);
    clear_history(app);
    cout << "OK INIT\n";
}

static void handle_build(App &app, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        cout << "ERR SYNTAX\n";
        return;
    }
    int building = building_index(tokens[1]);
    if (building < 0) {
        cout << "ERR ARGS\n";
        return;
    }
    int count = 0;
    const char *error = nullptr;
    if (!bounded(tokens[2], 1, 100, count, error)) {
        cout << "ERR " << error << "\n";
        return;
    }
    const char *failure = do_build(app, building, count);
    if (failure != nullptr) {
        cout << "ERR " << failure << "\n";
        return;
    }
    cout << "OK BUILD " << tokens[1] << " " << count << " "
         << total_buildings(app.kingdoms[0]) << "\n";
}

static void handle_train(App &app, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        cout << "ERR SYNTAX\n";
        return;
    }
    int unit = unit_index(tokens[1]);
    if (unit < 0) {
        cout << "ERR ARGS\n";
        return;
    }
    int count = 0;
    const char *error = nullptr;
    if (!bounded(tokens[2], 1, 500, count, error)) {
        cout << "ERR " << error << "\n";
        return;
    }
    const char *failure = do_train(app, unit, count);
    if (failure != nullptr) {
        cout << "ERR " << failure << "\n";
        return;
    }
    cout << "OK TRAIN " << tokens[1] << " " << count << " "
         << army_total(app.kingdoms[0]) << "\n";
}

static void handle_turn(App &app, const vector<string> &tokens) {
    if (tokens.size() != 2) {
        cout << "ERR SYNTAX\n";
        return;
    }
    int ticks = 0;
    const char *error = nullptr;
    if (!bounded(tokens[1], 1, 50, ticks, error)) {
        cout << "ERR " << error << "\n";
        return;
    }
    do_turn(app, ticks);
    cout << "OK TURN " << app.tick << " " << app.kingdoms[0].gold << " "
         << app.kingdoms[0].food << "\n";
}

static void handle_march(App &app, const vector<string> &tokens) {
    if (tokens.size() != 4) {
        cout << "ERR SYNTAX\n";
        return;
    }
    int unit = unit_index(tokens[2]);
    if (unit < 0) {
        cout << "ERR ARGS\n";
        return;
    }
    int count = 0;
    const char *error = nullptr;
    if (!bounded(tokens[3], 1, 500, count, error)) {
        cout << "ERR " << error << "\n";
        return;
    }
    MarchResult outcome;
    const char *failure = do_march(app, tokens[1], unit, count, outcome);
    if (failure != nullptr) {
        cout << "ERR " << failure << "\n";
        return;
    }
    cout << "OK MARCH " << tokens[1] << " " << (outcome.win ? "WIN" : "LOSE")
         << " " << outcome.lost << " " << outcome.defender_lost << " "
         << outcome.lands << "\n";
}

static void handle_undo(App &app, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        cout << "ERR SYNTAX\n";
        return;
    }
    if (!undo(app)) {
        cout << "ERR HISTORY\n";
        return;
    }
    cout << "OK UNDO " << history_depth(app) << "\n";
}

static void handle_rank(App &app, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        cout << "ERR SYNTAX\n";
        return;
    }
    vector<Kingdom *> ranked = order(app);
    for (size_t index = 0; index < ranked.size(); index += 1) {
        Kingdom *kingdom = ranked[index];
        cout << "RANK " << (index + 1) << " " << kingdom->kid << " "
             << score(*kingdom) << " " << army_total(*kingdom) << " "
             << kingdom->lands << " " << kingdom->gold << "\n";
    }
    cout << "END\n";
}

static void handle_stats(App &app, const vector<string> &tokens) {
    if (tokens.size() != 1) {
        cout << "ERR SYNTAX\n";
        return;
    }
    for (const string &line : stats_lines(app)) {
        cout << line << "\n";
    }
    cout << "END\n";
}

static void dispatch(App &app, const vector<string> &tokens) {
    const string &command = tokens[0];
    if (!is_known(command)) {
        cout << "ERR UNKNOWN\n";
        return;
    }
    if (!app.initialized && command != "INIT") {
        cout << "ERR STATE\n";
        return;
    }
    if (command == "INIT") {
        handle_init(app, tokens);
    } else if (command == "BUILD") {
        handle_build(app, tokens);
    } else if (command == "TRAIN") {
        handle_train(app, tokens);
    } else if (command == "TURN") {
        handle_turn(app, tokens);
    } else if (command == "MARCH") {
        handle_march(app, tokens);
    } else if (command == "UNDO") {
        handle_undo(app, tokens);
    } else if (command == "RANK") {
        handle_rank(app, tokens);
    } else {
        handle_stats(app, tokens);
    }
}

int main() {
    ios::sync_with_stdio(false);
    App app;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (is_quit(tokens)) {
            break;
        }
        dispatch(app, tokens);
    }
    return 0;
}
