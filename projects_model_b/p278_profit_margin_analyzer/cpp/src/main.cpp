#include "common.hpp"

using namespace std;
using namespace engine;

static Outcome dispatch(const string &command, const map<string, string> &params,
                        Registry &registry, JournalLog &journal,
                        const MetricsCalculator &calculator) {
    if (command == "EXIT" || command == "QUIT") {
        Outcome outcome;
        outcome.stop = true;
        if (!params.empty()) {
            outcome.stop = false;
            outcome.lines.push_back(statusText(Status::BadArg));
        }
        return outcome;
    }
    if (command == "REGISTER") {
        return opsRegister(registry, journal, params);
    }
    if (command == "UPDATE") {
        return opsUpdate(registry, journal, params);
    }
    if (command == "REMOVE") {
        return opsRemove(registry, journal, params);
    }
    if (command == "ROLLBACK") {
        return opsRollback(registry, journal, params);
    }
    if (command == "FILTER") {
        return srchFilter(registry, params);
    }
    if (command == "LEADERBOARD") {
        return srchLeaderboard(registry, params);
    }
    if (command == "REPORT") {
        return metReport(registry, calculator, params);
    }
    Outcome outcome;
    outcome.lines.push_back(statusText(Status::Unknown));
    return outcome;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    const MetricsCalculator calculator;
    string line;
    while (getline(cin, line)) {
        ParsedLine parsed;
        string error;
        if (lexParseLine(line, parsed, error) != Status::Ok) {
            cout << error << '\n';
            continue;
        }
        if (parsed.command.empty()) {
            continue;
        }
        const Outcome outcome = dispatch(parsed.command, parsed.params, registry,
                                         journal, calculator);
        for (const string &response : outcome.lines) {
            cout << response << '\n';
        }
        if (outcome.stop) {
            break;
        }
    }
    return 0;
}
