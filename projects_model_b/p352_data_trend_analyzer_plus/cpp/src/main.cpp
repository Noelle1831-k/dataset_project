#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool known_command(const string &command) {
    return command == "REGISTER" || command == "INGEST" || command == "REVISE" ||
           command == "ROLLBACK" || command == "FILTER" || command == "FORECAST";
}

CommandResult dispatch(const string &command, const Args &args,
                       Registry &registry, OperationEngine &operations) {
    if (command == "REGISTER") {
        return operations.register_series(args);
    }
    if (command == "INGEST") {
        return operations.ingest(args);
    }
    if (command == "REVISE") {
        return operations.revise(args);
    }
    if (command == "ROLLBACK") {
        return operations.rollback(args);
    }
    if (command == "FILTER") {
        return filter_series(registry, args);
    }
    return forecast_lines(registry, args);
}

}  // namespace

int main() {
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        ParseResult parsed = parse_line(line);
        if (parsed.status != Status::Ok) {
            cout << "ERR " << status_code(parsed.status) << '\n';
            continue;
        }
        if (parsed.line.command.empty()) {
            continue;
        }
        if (parsed.line.command == "EXIT" || parsed.line.command == "QUIT") {
            if (!parsed.line.args.empty()) {
                cout << "ERR ARG\n";
                continue;
            }
            break;
        }
        if (!known_command(parsed.line.command)) {
            cout << "ERR CMD\n";
            continue;
        }
        CommandResult result = dispatch(parsed.line.command, parsed.line.args,
                                        registry, operations);
        if (result.status != Status::Ok) {
            cout << "ERR " << status_code(result.status) << '\n';
        } else {
            for (const string &output : result.lines) {
                cout << output << '\n';
            }
        }
    }
    return 0;
}
