#include "common.hpp"
using namespace std;
using namespace engine;

HandleResult engine::handle_line(const string &line, Registry &registry,
                                 OperationEngine &engine) {
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return HandleResult{{}, false};
    }
    string command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "EXIT" || command == "QUIT") {
        ensure_arity(args.size(), 0, 0);
        return HandleResult{{}, true};
    }
    if (command == "REGISTER") {
        ensure_arity(args.size(), 4, 4);
        Workspace workspace = engine.register_workspace(args[0], args[1], args[2], args[3]);
        return HandleResult{{"OK REGISTER " + render_workspace(workspace)}, false};
    }
    if (command == "UPDATE") {
        ensure_arity(args.size(), 2, 5);
        if (!valid_identifier(args[0])) throw ProtocolError("BAD_ID");
        map<string, string> fields = parse_key_values(
            vector<string>(args.begin() + 1, args.end()));
        Workspace workspace = engine.update_workspace(args[0], fields);
        return HandleResult{{"OK UPDATE " + render_workspace(workspace)}, false};
    }
    if (command == "REMOVE") {
        ensure_arity(args.size(), 1, 1);
        if (!valid_identifier(args[0])) throw ProtocolError("BAD_ID");
        Workspace old = engine.remove_workspace(args[0]);
        return HandleResult{{"OK REMOVE id=" + old.wid + " seats=" + to_string(old.seats) +
                             " occupied=" + to_string(old.occupied)}, false};
    }
    if (command == "ROLLBACK") {
        ensure_arity(args.size(), 0, 1);
        size_t steps = args.empty() ? 1 : static_cast<size_t>(parse_int(args[0], 1, 1000));
        size_t done = engine.rollback(steps);
        return HandleResult{{"OK ROLLBACK steps=" + to_string(done) +
                             " remaining=" + to_string(engine.journal_remaining())}, false};
    }
    if (command == "FILTER") {
        ensure_arity(args.size(), 0, 5);
        map<string, string> fields = parse_key_values(args);
        auto zone = fields.find("zone");
        if (zone != fields.end() && !valid_identifier(zone->second)) {
            throw ProtocolError("BAD_ID");
        }
        FilterCriteria criteria = validate_criteria(fields);
        vector<Workspace> selected = filter_workspaces(registry.ordered(), criteria);
        vector<string> lines{"OK FILTER count=" + to_string(selected.size())};
        for (const Workspace &workspace : selected) {
            lines.push_back(render_workspace(workspace));
        }
        return HandleResult{lines, false};
    }
    if (command == "REPORT") {
        ensure_arity(args.size(), 0, 0);
        if (registry.size() == 0) throw ProtocolError("EMPTY");
        MetricsCalculator calculator(registry.ordered());
        return HandleResult{{calculator.render_report(registry.totals())}, false};
    }
    if (command == "LEADERBOARD") {
        ensure_arity(args.size(), 0, 1);
        size_t limit = args.empty() ? 3 : static_cast<size_t>(parse_int(args[0], 1, 100));
        if (registry.size() == 0) throw ProtocolError("EMPTY");
        vector<Workspace> top = leaderboard(registry.ordered(), limit);
        vector<string> lines{"OK LEADERBOARD count=" + to_string(top.size())};
        for (size_t index = 0; index < top.size(); ++index) {
            lines.push_back("RANK rank=" + to_string(index + 1) + " id=" + top[index].wid +
                            " utilization_bps=" + to_string(utilization_bps(top[index])));
        }
        return HandleResult{lines, false};
    }
    throw ProtocolError("UNKNOWN_COMMAND");
}

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            HandleResult result = handle_line(line, registry, engine);
            for (const string &output : result.lines) {
                cout << output << "\n";
            }
            if (result.stop) break;
        } catch (const ProtocolError &error) {
            cout << "ERR " << error.code() << "\n";
        } catch (const exception &) {
            cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
