#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
Status dispatch(OperationEngine &engine, Journal &journal, const MetricsCalculator &metrics,
                Registry &registry, const string &command, const map<string, string> &args,
                vector<string> &out) {
    if (command == "REGISTER") return engine.apply_register(args, out);
    if (command == "ASSIGN") return engine.apply_assign(args, out);
    if (command == "UPDATE") return engine.apply_update(args, out);
    if (command == "REMOVE") return engine.apply_remove(args, out);
    if (command == "FILTER") return apply_filter(registry, args, metrics, out);
    if (command == "LEADERBOARD") return run_leaderboard(registry, args, metrics, out);
    if (command == "ROLLBACK") {
        Status status = reject_extra(args, {"steps"});
        if (status != Status::Ok) return status;
        if (!has_key(args, "steps")) return Status::Syntax;
        i64 steps = 0;
        status = parse_int(args.at("steps"), 1, 1000, steps);
        if (status != Status::Ok) return status;
        return journal.rollback(registry, steps, out);
    }
    return Status::Syntax;
}
} // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Registry registry;
    Journal journal;
    MetricsCalculator metrics;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\n") == string::npos) continue;
        string command;
        map<string, string> args;
        Status status = parse_line(line, command, args);
        if (status != Status::Ok) {
            cout << "ERR " << engine::error_code(status) << "\n";
            continue;
        }
        if (command == "EXIT" || command == "QUIT") {
            if (!args.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        vector<string> out;
        status = dispatch(engine, journal, metrics, registry, command, args, out);
        if (status != Status::Ok) {
            cout << "ERR " << engine::error_code(status) << "\n";
            continue;
        }
        for (const string &text : out) cout << text << "\n";
    }
    return 0;
}
