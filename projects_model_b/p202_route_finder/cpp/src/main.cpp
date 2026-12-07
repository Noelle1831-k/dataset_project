#include "common.hpp"
using namespace std;
using namespace engine;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Repository repository;
    Journal journal;
    Engine engine(repository, journal);
    string line;
    while (getline(cin, line)) {
        const vector<string> tokens = tokenize(line);
        if (tokens.empty()) continue;
        const string command = tokens[0];
        const vector<string> args(tokens.begin() + 1, tokens.end());
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                cout << "ERR BAD_ARG\n";
                continue;
            }
            break;
        }
        vector<string> lines;
        if (command == "ADD_ROAD") lines = engine.add(args);
        else if (command == "UPDATE_ROAD") lines = engine.update(args);
        else if (command == "REMOVE_ROAD") lines = engine.remove(args);
        else if (command == "INSPECT") lines = engine.inspect(args);
        else if (command == "ROUTE") lines = engine.route(args);
        else if (command == "FILTER") lines = engine.filter(args);
        else if (command == "LEADERBOARD") lines = engine.leaderboard(args);
        else if (command == "ROLLBACK") lines = engine.rollback(args);
        else if (command == "REPORT") lines = engine.report(args);
        else lines = {"ERR UNKNOWN_CMD"};
        for (const string& output : lines) cout << output << '\n';
    }
    return 0;
}
