#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
struct CliResult {
    vector<string> lines;
    bool stop = false;
};

CliResult dispatch(const ParsedLine &parsed, Registry &registry, Journal &journal,
                   OperationEngine &operations) {
    const string &command = parsed.command;
    if (command == "EXIT" || command == "QUIT") {
        if (!parsed.args.empty()) {
            throw ProtocolError{Status::BadArg};
        }
        return CliResult{{}, true};
    }
    if (command == "REGISTER") {
        return CliResult{operations.registerHunter(parsed.args), false};
    }
    if (command == "HUNT") {
        return CliResult{operations.hunt(parsed.args), false};
    }
    if (command == "CRAFT") {
        return CliResult{operations.craft(parsed.args), false};
    }
    if (command == "ROLLBACK") {
        return CliResult{operations.replay(parsed.args), false};
    }
    if (command == "FILTER") {
        return CliResult{filterTargets(registry, parsed.args), false};
    }
    if (command == "LEADERBOARD") {
        return CliResult{leaderboard(registry, parsed.args), false};
    }
    if (command == "REPORT") {
        return CliResult{buildReport(registry, journal, parsed.args), false};
    }
    throw ProtocolError{Status::UnknownCmd};
}
}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            ParsedLine parsed;
            if (!parseLine(line, parsed)) {
                continue;
            }
            const CliResult result = dispatch(parsed, registry, journal, operations);
            for (const string &output : result.lines) {
                cout << output << '\n';
            }
            if (result.stop) {
                return 0;
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << statusCode(error.status) << '\n';
        }
    }
    return 0;
}
