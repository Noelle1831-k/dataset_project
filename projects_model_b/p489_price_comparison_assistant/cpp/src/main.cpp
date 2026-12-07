#include "common.hpp"

using namespace std;
using namespace engine;

CommandResult engine::dispatch(const string &command,
                               const vector<string> &args,
                               OperationEngine &operations,
                               const SearchEngine &search,
                               const ReportEngine &reports) {
    if (command == "REGISTER") {
        return operations.registerOffer(args);
    }
    if (command == "UPDATE") {
        return operations.updateOffer(args);
    }
    if (command == "REMOVE") {
        return operations.removeOffer(args);
    }
    if (command == "ROLLBACK") {
        return operations.rollback(args);
    }
    if (command == "FILTER") {
        return search.filter(args);
    }
    if (command == "COMPARE") {
        return search.compare(args);
    }
    if (command == "REPORT") {
        return reports.report(args);
    }
    if (command == "EXIT" || command == "QUIT") {
        CommandResult result;
        if (!args.empty()) {
            result.status = Status::Syntax;
        } else {
            result.stop = true;
        }
        return result;
    }
    CommandResult unknown;
    unknown.status = Status::Unknown;
    return unknown;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    SearchEngine search(registry);
    ReportEngine reports(registry);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (!lex::tokenBudgetOk(tokens)) {
            cout << domain::code(Status::Syntax) << '\n';
            continue;
        }
        const string command = lex::normalizeCommand(tokens[0]);
        const vector<string> args(tokens.begin() + 1, tokens.end());
        const CommandResult result = dispatch(command, args, operations, search, reports);
        if (result.status != Status::Ok) {
            cout << domain::code(result.status) << '\n';
            continue;
        }
        for (const string &output : result.lines) {
            cout << output << '\n';
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
