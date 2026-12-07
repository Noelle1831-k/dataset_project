#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
Reply route(OperationEngine &engine, const string &command, const vector<string> &tokens) {
    vector<string> arguments(tokens.begin() + 1, tokens.end());
    if (command == "FILTER") {
        return runFilter(engine.registry, arguments);
    }
    if (command == "LEADERBOARD") {
        return runLeaderboard(engine.registry, arguments);
    }
    if (command == "REPORT") {
        return runReport(engine.registry, arguments);
    }
    return engine.handle(command, tokens);
}

bool executeLine(OperationEngine &engine, const string &line, bool &stop) {
    stop = false;
    vector<string> tokens = splitTokens(line);
    if (tokens.empty()) {
        return true;
    }
    string command = commandOf(tokens);
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() == 1) {
            stop = true;
        } else {
            cout << "ERR SYNTAX\n";
        }
        return true;
    }
    Reply reply = route(engine, command, tokens);
    for (const string &output : reply.lines) {
        cout << output << '\n';
    }
    return reply.ok;
}
} // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string line;
    bool stop = false;
    while (!stop && getline(cin, line)) {
        executeLine(engine, line, stop);
    }
    return 0;
}
