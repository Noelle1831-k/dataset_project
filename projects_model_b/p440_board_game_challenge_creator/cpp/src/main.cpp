#include "common.hpp"

using namespace std;

namespace {

vector<string> dispatch(engine::OperationEngine &state, const string &cmd,
                        const map<string, string> &pairs) {
    if (cmd == "CREATE") {
        return state.create(pairs);
    }
    if (cmd == "CONFIG") {
        return state.config(pairs);
    }
    if (cmd == "MISSION") {
        return state.mission(pairs);
    }
    if (cmd == "SCORE") {
        return state.score(pairs);
    }
    if (cmd == "ROLLBACK") {
        return state.rollback(pairs);
    }
    if (cmd == "FILTER") {
        return engine::filter_command(state.registry, pairs);
    }
    if (cmd == "LEADERBOARD") {
        return engine::leaderboard_command(state.registry, pairs);
    }
    return vector<string>{"ERR UNKNOWN_CMD"};
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    engine::OperationEngine state;
    string raw;
    while (getline(cin, raw)) {
        engine::Line line = engine::tokenize(raw);
        if (!line.ok) {
            if (line.code != "EMPTY") {
                cout << "ERR " << line.code << "\n";
            }
            continue;
        }
        if (line.cmd == "EXIT" || line.cmd == "QUIT") {
            break;
        }
        vector<string> lines = dispatch(state, line.cmd, line.pairs);
        for (const string &rendered : lines) {
            cout << rendered << "\n";
        }
    }
    return 0;
}
