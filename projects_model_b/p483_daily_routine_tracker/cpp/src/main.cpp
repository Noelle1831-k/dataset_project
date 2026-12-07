#include "common.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;
using namespace engine;

static void emit_error(const string &code) {
    cout << "ERR " << code << "\n";
}

static void emit_result(const OpResult &result, const string &command) {
    if (!result.ok) {
        emit_error(result.code);
        return;
    }
    if (!result.id.empty()) {
        cout << "OK " << command << " id=" << result.id
             << " version=" << result.version << "\n";
    } else {
        cout << "OK ROLLBACK version=" << result.version << "\n";
    }
}

static bool metric_known(const string &metric) {
    for (const char *name : METRIC_NAMES) {
        if (metric == name) {
            return true;
        }
    }
    return false;
}

static void handle_register(const map<string, string> &args, OperationEngine &engine) {
    reject_unknown(args, {"id", "name", "target", "priority", "days"});
    require_keys(args, {"id", "name", "target", "priority", "days"});
    OpResult result = engine.register_routine(parse_identifier(args.at("id")),
        parse_name(args.at("name")), parse_integer(args.at("target"), 1, 1440),
        parse_integer(args.at("priority"), 1, 5), parse_days(args.at("days")));
    emit_result(result, "REGISTER");
}

static void handle_log(const map<string, string> &args, OperationEngine &engine) {
    reject_unknown(args, {"id", "slot", "minutes"});
    require_keys(args, {"id", "slot", "minutes"});
    OpResult result = engine.log_slot(parse_identifier(args.at("id")),
        parse_integer(args.at("slot"), 0, 27),
        parse_integer(args.at("minutes"), 0, 1440));
    emit_result(result, "LOG");
}

static void handle_update(const map<string, string> &args, OperationEngine &engine) {
    reject_unknown(args, {"id", "target", "priority", "days"});
    require_keys(args, {"id"});
    bool has_target = args.count("target") != 0;
    bool has_priority = args.count("priority") != 0;
    bool has_days = args.count("days") != 0;
    i64 target = has_target ? parse_integer(args.at("target"), 1, 1440) : 0;
    i64 priority = has_priority ? parse_integer(args.at("priority"), 1, 5) : 0;
    i64 days_mask = has_days ? parse_days(args.at("days")) : 0;
    OpResult result = engine.update_routine(parse_identifier(args.at("id")),
        has_target, target, has_priority, priority, has_days, days_mask);
    emit_result(result, "UPDATE");
}

static void handle_remove(const map<string, string> &args, OperationEngine &engine) {
    reject_unknown(args, {"id"});
    require_keys(args, {"id"});
    OpResult result = engine.remove_routine(parse_identifier(args.at("id")));
    emit_result(result, "REMOVE");
}

static void handle_leaderboard(const map<string, string> &args, const Registry &registry) {
    reject_unknown(args, {"metric", "limit", "priority", "min"});
    require_keys(args, {"metric", "limit"});
    if (!metric_known(args.at("metric"))) {
        throw ProtocolError{"BAD_VALUE"};
    }
    i64 limit = parse_integer(args.at("limit"), 1, 10);
    bool has_priority = args.count("priority") != 0;
    i64 priority = has_priority ? parse_integer(args.at("priority"), 1, 5) : 0;
    i64 minimum = args.count("min") != 0 ? parse_integer(args.at("min"), 0, 100000) : 0;
    vector<Metrics> rows = build_leaderboard(registry.routines(), args.at("metric"),
        limit, has_priority, priority, minimum);
    cout << format_board_header(args.at("metric"), rows.size()) << "\n";
    for (size_t index = 0; index < rows.size(); ++index) {
        cout << format_rank(index + 1, rows[index], args.at("metric")) << "\n";
    }
}

static void handle_report(const map<string, string> &args, const Registry &registry) {
    reject_unknown(args, {"id"});
    require_keys(args, {"id"});
    Routine *routine = const_cast<Registry &>(registry).find(parse_identifier(args.at("id")));
    if (routine == nullptr) {
        throw ProtocolError{"NOT_FOUND"};
    }
    cout << format_report(evaluate_metrics(*routine)) << "\n";
}

static bool handle_line(const string &line, Registry &registry, OperationEngine &engine) {
    if (line.size() > 512) {
        emit_error("LINE_TOO_LONG");
        return false;
    }
    vector<string> tokens = tokenize_line(line);
    if (tokens.empty()) {
        return false;
    }
    vector<string> rest(tokens.begin() + 1, tokens.end());
    const string &command = tokens[0];
    if (command == "EXIT" || command == "QUIT") {
        if (!rest.empty()) {
            emit_error("SYNTAX");
        }
        return rest.empty();
    }
    if (command == "REGISTER") {
        handle_register(decode_arguments(rest), engine);
    } else if (command == "LOG") {
        handle_log(decode_arguments(rest), engine);
    } else if (command == "UPDATE") {
        handle_update(decode_arguments(rest), engine);
    } else if (command == "REMOVE") {
        handle_remove(decode_arguments(rest), engine);
    } else if (command == "ROLLBACK") {
        reject_unknown(decode_arguments(rest), {});
        emit_result(engine.rollback(), "ROLLBACK");
    } else if (command == "LEADERBOARD") {
        handle_leaderboard(decode_arguments(rest), registry);
    } else if (command == "REPORT") {
        handle_report(decode_arguments(rest), registry);
    } else {
        emit_error("UNKNOWN_COMMAND");
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    string line;
    while (getline(cin, line)) {
        try {
            if (handle_line(line, registry, engine)) {
                break;
            }
        } catch (const ProtocolError &error) {
            emit_error(error.code);
        }
    }
    return 0;
}
