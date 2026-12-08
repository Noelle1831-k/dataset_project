#include "common.hpp"

using namespace std;
using namespace engine;

static bool dispatch(const Lexed& command, Registry& registry,
                     OperationEngine& operations, vector<string>& lines) {
    const string& verb = command.verb;
    if (verb == "EXIT" || verb == "QUIT") {
        if (!command.args.empty()) {
            throw EngineError(Status::Syntax);
        }
        return true;
    }
    if (verb == "REGISTER") {
        lines = operations.register_team(command.args);
    } else if (verb == "RECRUIT") {
        lines = operations.recruit(command.args);
    } else if (verb == "TRAIN") {
        lines = operations.train(command.args);
    } else if (verb == "MATCH") {
        lines = operations.match(command.args);
    } else if (verb == "FILTER") {
        lines = filter_athletes(registry, command.args);
    } else if (verb == "LEADERBOARD") {
        lines = leaderboard(registry, command.args);
    } else if (verb == "ROLLBACK") {
        lines = operations.rollback(command.args);
    } else {
        throw EngineError(Status::Syntax);
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    JournalLog journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            Lexed command = lex_line(line);
            if (command.verb.empty()) {
                continue;
            }
            vector<string> lines;
            bool stop = dispatch(command, registry, operations, lines);
            for (const string& output : lines) {
                cout << output << '\n';
            }
            if (stop) {
                break;
            }
        } catch (const EngineError& error) {
            cout << "ERR " << status_code(error.status) << '\n';
        }
    }
    return 0;
}
