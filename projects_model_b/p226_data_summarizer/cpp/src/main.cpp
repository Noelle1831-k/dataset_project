#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
vector<string> dispatch(const string& command, const vector<string>& args,
                        OperationEngine& operations, const SearchService& search,
                        const MetricsService& metrics) {
    if (command == "ADD" || command == "UPDATE" ||
        command == "REMOVE" || command == "ROLLBACK") {
        return operations.handle(command, args);
    }
    if (command == "FILTER") return search.filter_lines(args);
    if (command == "SUMMARY") return metrics.summary_lines(args);
    return search.leaderboard_lines(args);
}
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    const SearchService search(registry);
    const MetricsService metrics(registry);
    string raw;
    while (getline(cin, raw)) {
        try {
            const Lexed lexed = split_line(raw);
            if (lexed.blank) continue;
            if (lexed.exit) {
                if (!lexed.command.args.empty()) throw ProtocolError{Status::Syntax};
                break;
            }
            const vector<string> lines = dispatch(lexed.command.cmd, lexed.command.args,
                                                  operations, search, metrics);
            for (const string& line : lines) cout << line << '\n';
        } catch (const ProtocolError& error) {
            cout << "ERR " << status_code(error.status) << '\n';
        } catch (...) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
