#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

vector<string> render_report(const map<string, string> &fields,
                             Registry &registry) {
    lex_require_keys(fields, {"mode", "k", "min", "max"});
    string mode = lex_mode(fields, {"summary", "top", "range", "stats"});
    if (mode == "summary") {
        lex_require_keys(fields, {"mode"});
        return met_summary_lines(registry.all(), registry.total_runs());
    }
    if (mode == "stats") {
        lex_require_keys(fields, {"mode"});
        return met_stats_lines(registry.all());
    }
    if (mode == "top") {
        lex_require_keys(fields, {"mode", "k"});
        int k = lex_optional_int(fields, "k", 1, 100, 5);
        return met_top_lines(registry.all(), k);
    }
    lex_require_keys(fields, {"mode", "min", "max"});
    i64 low = lex_optional_int(fields, "min", 0, 10000, 0);
    i64 high = lex_optional_int(fields, "max", 0, 10000, 10000);
    if (low > high) {
        throw ProtocolError("RANGE");
    }
    return met_range_lines(registry.all(), low, high);
}

vector<string> dispatch(const string &command, const map<string, string> &fields,
                        OperationEngine &operations) {
    if (command == "DEFINE") {
        return operations.define(fields);
    }
    if (command == "RUN") {
        return operations.run(fields);
    }
    if (command == "UPDATE") {
        return operations.update(fields);
    }
    if (command == "REMOVE") {
        return operations.remove(fields);
    }
    if (command == "ROLLBACK") {
        return operations.rollback(fields);
    }
    throw ProtocolError("COMMAND");
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) {
            continue;
        }
        try {
            Request request = lex_tokenize(line);
            if (request.command == "EXIT" || request.command == "QUIT") {
                lex_require_keys(request.fields, vector<string>{});
                break;
            }
            vector<string> output =
                request.command == "REPORT"
                    ? render_report(request.fields, registry)
                    : dispatch(request.command, request.fields, operations);
            for (const string &text : output) {
                cout << text << '\n';
            }
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code << '\n';
        } catch (const exception &) {
            cout << "ERR INTERNAL\n";
        }
    }
    return 0;
}
