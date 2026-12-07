#include "common.hpp"
using namespace std;
using namespace engine;

static const vector<string> REGISTER_KEYS = {
    "id", "category", "severity", "confidence", "source", "status"
};

static vector<string> register_required() {
    return vector<string>(REGISTER_KEYS.begin(), REGISTER_KEYS.begin() + 5);
}

static vector<string> cmd_register(Registry& registry, JournalLog& journal, const Args& args) {
    check_args(args, REGISTER_KEYS, register_required());
    const Threat threat = build_threat(args);
    if (registry.records.find(threat.ident) != registry.records.end()) {
        throw ProtocolError{"DUPLICATE"};
    }
    journal.record(registry);
    registry.add(threat);
    ostringstream line;
    line << "OK REGISTER id=" << threat.ident << " score=" << threat.score()
         << " alert=" << (threat.alert() ? 1 : 0);
    return {line.str()};
}

static vector<string> cmd_update(Registry& registry, JournalLog& journal, const Args& args) {
    check_args(args, {"id", "field", "value"}, {"id", "field", "value"});
    const string ident = parse_identifier(args.at("id"));
    const string field = lower_copy(args.at("field"));
    const Threat old = registry.get(ident);
    const Threat updated = with_update(old, field, args.at("value"));
    journal.record(registry);
    registry.replace(updated);
    return {"OK UPDATE id=" + ident + " field=" + field + " score=" + to_string(updated.score())};
}

static vector<string> cmd_remove(Registry& registry, JournalLog& journal, const Args& args) {
    check_args(args, {"id"}, {"id"});
    const string ident = parse_identifier(args.at("id"));
    registry.get(ident);
    journal.record(registry);
    registry.remove(ident);
    return {"OK REMOVE id=" + ident + " revision=" + to_string(registry.revision)};
}

static vector<string> cmd_inspect(Registry& registry, JournalLog&, const Args& args) {
    check_args(args, {"id"}, {"id"});
    const Threat& threat = registry.get(parse_identifier(args.at("id")));
    return {"RECORD " + canonical_row(threat) + " revision=" + to_string(registry.revision)};
}

static vector<string> cmd_filter(Registry& registry, JournalLog&, const Args& args) {
    const vector<Threat> rows = apply_filter(registry, args);
    vector<string> lines = {"COUNT " + to_string(rows.size())};
    for (const Threat& threat : rows) {
        lines.push_back("ROW " + canonical_row(threat));
    }
    return lines;
}

static vector<string> cmd_leaderboard(Registry& registry, JournalLog&, const Args& args) {
    i64 limit = 0;
    const vector<Threat> ranked = leaderboard(registry, args, limit);
    vector<string> lines = {"LEADERBOARD " + to_string(limit)};
    for (size_t index = 0; index < ranked.size(); index += 1) {
        lines.push_back("RANK " + to_string(index + 1) + " id=" + ranked[index].ident +
                        " score=" + to_string(ranked[index].score()));
    }
    return lines;
}

static vector<string> cmd_report(Registry& registry, JournalLog&, const Args&) {
    return {render_report(registry)};
}

static vector<string> cmd_rollback(Registry& registry, JournalLog& journal, const Args& args) {
    check_args(args, {"steps"}, {"steps"});
    const i64 steps = parse_integer(args.at("steps"), 0, 1000);
    const i64 restored = journal.rollback(registry, steps);
    return {"OK ROLLBACK restored=" + to_string(restored) +
            " revision=" + to_string(registry.revision)};
}

vector<string> engine::dispatch(Registry& registry, JournalLog& journal,
                                const string& command, const Args& args) {
    if (command == "REGISTER") {
        return cmd_register(registry, journal, args);
    }
    if (command == "UPDATE") {
        return cmd_update(registry, journal, args);
    }
    if (command == "REMOVE") {
        return cmd_remove(registry, journal, args);
    }
    if (command == "INSPECT") {
        return cmd_inspect(registry, journal, args);
    }
    if (command == "FILTER") {
        return cmd_filter(registry, journal, args);
    }
    if (command == "LEADERBOARD") {
        return cmd_leaderboard(registry, journal, args);
    }
    if (command == "REPORT") {
        return cmd_report(registry, journal, args);
    }
    if (command == "ROLLBACK") {
        return cmd_rollback(registry, journal, args);
    }
    throw ProtocolError{"SYNTAX"};
}
