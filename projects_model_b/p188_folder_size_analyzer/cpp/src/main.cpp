#include "common.hpp"
#include <iostream>

using namespace std;
using namespace engine;

namespace {

bool is_mutating(const string& command) {
    return command == "REGISTER" || command == "UPDATE" ||
           command == "REMOVE" || command == "ROLLBACK";
}

bool is_query(const string& command) {
    return command == "FILTER" || command == "LEADERBOARD" ||
           command == "REPORT" || command == "INSPECT";
}

void print_lines(const vector<string>& lines) {
    for (const string& line : lines) {
        cout << line << '\n';
    }
}

vector<string> inspect_command(OperationEngine& engine,
                               const map<string, string>& args) {
    const Status status = lex_require_keys(args, {"id"});
    if (status != Status::Ok) {
        return vector<string>{lex_status_text(status)};
    }
    const string fid = args.at("id");
    if (!lex_valid_id(fid)) {
        return vector<string>{lex_status_text(Status::BadArg)};
    }
    const Folder* folder = reg_lookup(*engine.registry, fid);
    if (folder == nullptr) {
        return vector<string>{lex_status_text(Status::NotFound)};
    }
    return met_render_inspect(*folder, *engine.registry);
}

vector<string> dispatch(const string& command, const map<string, string>& args,
                        OperationEngine& engine) {
    if (command == "REGISTER") {
        return ops_register(engine, args);
    }
    if (command == "UPDATE") {
        return ops_update(engine, args);
    }
    if (command == "REMOVE") {
        return ops_remove(engine, args);
    }
    if (command == "ROLLBACK") {
        return ops_rollback(engine, args);
    }
    if (command == "FILTER") {
        Status status = Status::Ok;
        vector<Folder> rows = srch_filter(*engine.registry, args, status);
        if (status != Status::Ok) {
            return vector<string>{lex_status_text(status)};
        }
        return met_render_filter(rows, *engine.registry);
    }
    if (command == "LEADERBOARD") {
        Status status = Status::Ok;
        i64 limit = 0;
        vector<Ranked> ranked = srch_leaderboard(*engine.registry, args, limit, status);
        if (status != Status::Ok) {
            return vector<string>{lex_status_text(status)};
        }
        return met_render_leaderboard(ranked, limit);
    }
    if (command == "REPORT") {
        const Status status = lex_require_keys(args, {});
        if (status != Status::Ok) {
            return vector<string>{lex_status_text(status)};
        }
        return met_render_report(*engine.registry);
    }
    return inspect_command(engine, args);
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    Journal journal;
    OperationEngine engine;
    engine.registry = &registry;
    engine.journal = &journal;
    string line;
    while (getline(cin, line)) {
        LineScan scan = lex_scan_line(line);
        if (scan.command.empty()) {
            continue;
        }
        if (scan.command == "EXIT" || scan.command == "QUIT") {
            break;
        }
        if (!is_mutating(scan.command) && !is_query(scan.command)) {
            cout << lex_status_text(Status::Unknown) << '\n';
            continue;
        }
        if (scan.status != Status::Ok) {
            cout << lex_status_text(scan.status) << '\n';
            continue;
        }
        print_lines(dispatch(scan.command, scan.args, engine));
    }
    return 0;
}
