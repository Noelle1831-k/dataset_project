#include "common.hpp"
#include <iostream>

using namespace std;
using namespace engine;

namespace {
vector<string> dispatch(const string& verb, const vector<string>& args,
                        TaskRegistry& registry, OperationEngine& engine) {
    if (verb == "REGISTER") {
        require_arity(args, 4);
        return engine.register_task(parse_name(args[0], 16), parse_name(args[1], 24),
                                    static_cast<int>(parse_int(args[2], 1, 5)),
                                    parse_int(args[3], 1, 600));
    }
    if (verb == "UPDATE") {
        require_arity(args, 3);
        return engine.update(parse_name(args[0], 16),
                             static_cast<int>(parse_int(args[1], 1, 5)),
                             parse_int(args[2], 1, 600));
    }
    if (verb == "PROGRESS") {
        require_arity(args, 2);
        return engine.progress(parse_name(args[0], 16), parse_int(args[1], 1, 1440));
    }
    if (verb == "REMOVE") {
        require_arity(args, 1);
        return engine.remove(parse_name(args[0], 16));
    }
    if (verb == "FILTER") {
        require_arity(args, 4);
        const string status = parse_status(args[0], true);
        const int low = static_cast<int>(parse_int(args[1], 1, 5));
        const int high = static_cast<int>(parse_int(args[2], 1, 5));
        if (low > high) throw CommandError("BAD_ARG");
        const int limit = static_cast<int>(parse_int(args[3], 1, 100));
        const vector<Task> chosen = filter_tasks(registry.all(), status, low, high, limit);
        vector<string> lines{"OK FILTER count=" + to_string(chosen.size())};
        for (const Task& task : chosen) lines.push_back(render_task(task));
        return lines;
    }
    if (verb == "REPORT") {
        require_arity(args, 0);
        return {render_report(registry)};
    }
    if (verb == "ROLLBACK") {
        require_arity(args, 1);
        return engine.rollback(static_cast<int>(parse_int(args[0], 1, 10000)));
    }
    throw CommandError("UNKNOWN");
}
}

int main() {
    ios::sync_with_stdio(false);
    TaskRegistry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        auto line = lex_line(raw);
        if (!line) continue;
        if (line->verb == "EXIT" || line->verb == "QUIT") break;
        try {
            for (const string& output : dispatch(line->verb, line->args, registry, engine)) {
                cout << output << '\n';
            }
        } catch (const CommandError& error) {
            cout << "ERR " << error.code << '\n';
        } catch (...) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
