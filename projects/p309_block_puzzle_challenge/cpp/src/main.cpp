#include "app.hpp"

using namespace std;

vector<string> dispatch(State &state, const Command &command) {
    if (command.name == "INIT") {
        return cmd_init(state, command.args);
    }
    if (command.name == "OFFER") {
        return cmd_offer(state, command.args);
    }
    if (command.name == "PLACE") {
        return cmd_place(state, command.args);
    }
    if (command.name == "UNDO") {
        return cmd_undo(state, command.args);
    }
    if (command.name == "STATE") {
        return cmd_state(state, command.args);
    }
    if (command.name == "CELL") {
        return cmd_cell(state, command.args);
    }
    if (command.name == "SCORES") {
        return cmd_scores(state, command.args);
    }
    if (command.name == "STATS") {
        return cmd_stats(state, command.args);
    }
    return {"ERR BAD_CMD"};
}

int run_stream(State &state) {
    string line;
    while (getline(cin, line)) {
        Command command = read_command(line);
        if (command.empty) {
            continue;
        }
        if (command.name == "QUIT") {
            break;
        }
        vector<string> out = dispatch(state, command);
        for (size_t i = 0; i < out.size(); ++i) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}

int main() {
    State state = new_state();
    return run_stream(state);
}
