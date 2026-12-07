#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

typedef vector<string> (*Handler)(OperationEngine &, const Lexed &);

vector<string> handle_register(OperationEngine &engine, const Lexed &lexed) {
    lex_reject_extra(lexed, {"id", "name", "plan", "baseline"});
    string pid = lex_require(lexed, "id");
    string name = lex_require(lexed, "name");
    string plan = lex_word(lexed, "plan", dom_plans(), true, "");
    i64 baseline = lex_int(lexed, "baseline", 0, 800, true, 0);
    return {engine.register_patient(pid, name, plan, baseline)};
}

vector<string> handle_milestone(OperationEngine &engine, const Lexed &lexed) {
    lex_reject_extra(lexed, {"id", "kind", "points"});
    string pid = lex_require(lexed, "id");
    string kind = lex_word(lexed, "kind", dom_kinds(), true, "");
    i64 points = lex_int(lexed, "points", 0, 200, true, 0);
    return {engine.add_milestone(pid, kind, points)};
}

vector<string> handle_update(OperationEngine &engine, const Lexed &lexed) {
    lex_reject_extra(lexed, {"id", "status"});
    string pid = lex_require(lexed, "id");
    string status = lex_word(lexed, "status", dom_statuses(), true, "");
    return {engine.update_status(pid, status)};
}

vector<string> handle_report(OperationEngine &engine, const Lexed &lexed) {
    lex_reject_extra(lexed, {"id"});
    return {engine.report(lex_require(lexed, "id"))};
}

vector<string> handle_filter(OperationEngine &engine, const Lexed &lexed) {
    static const vector<string> sorts = {"score", "id", "name"};
    lex_reject_extra(lexed, {"status", "plan", "min_score", "kind", "sort", "k"});
    string status_value;
    string plan_value;
    string kind_value;
    bool has_status = lexed.has("status");
    bool has_plan = lexed.has("plan");
    bool has_kind = lexed.has("kind");
    bool has_min = lexed.has("min_score");
    if (has_status) {
        status_value = lex_word(lexed, "status", dom_statuses(), true, "");
    }
    if (has_plan) {
        plan_value = lex_word(lexed, "plan", dom_plans(), true, "");
    }
    if (has_kind) {
        kind_value = lex_word(lexed, "kind", dom_kinds(), true, "");
    }
    i64 min_score = lex_int(lexed, "min_score", 0, 1000, false, 0);
    string sort_key = lex_word(lexed, "sort", sorts, false, "score");
    i64 limit = lex_int(lexed, "k", 0, 100, false, 0);
    vector<Patient *> selected = srch_filter(
        engine.registry,
        has_status ? &status_value : nullptr,
        has_plan ? &plan_value : nullptr,
        has_kind ? &kind_value : nullptr,
        has_min, min_score, sort_key, limit);
    return met_filter_block(selected);
}

vector<string> handle_leaderboard(OperationEngine &engine, const Lexed &lexed) {
    lex_reject_extra(lexed, {"k"});
    i64 top_k = lex_int(lexed, "k", 1, 50, true, 0);
    if (engine.registry.size() == 0) {
        throw EngineError(Status::Empty);
    }
    return met_leaderboard_block(srch_leaderboard(engine.registry, top_k));
}

vector<string> handle_rollback(OperationEngine &engine, const Lexed &lexed) {
    lex_reject_extra(lexed, {"id", "steps"});
    string pid_value;
    bool has_pid = lexed.has("id");
    if (has_pid) {
        pid_value = lex_require(lexed, "id");
    }
    i64 steps = lex_int(lexed, "steps", 1, 99, false, 1);
    return {engine.rollback(has_pid ? &pid_value : nullptr, steps)};
}

const std::map<std::string, Handler> &route_table() {
    static const map<string, Handler> table = {
        {"REGISTER", handle_register},
        {"MILESTONE", handle_milestone},
        {"UPDATE", handle_update},
        {"REPORT", handle_report},
        {"FILTER", handle_filter},
        {"LEADERBOARD", handle_leaderboard},
        {"ROLLBACK", handle_rollback},
    };
    return table;
}

}  // namespace

int main() {
    Registry registry;
    JournalLog journal;
    OperationEngine engine(registry, journal);
    const map<string, Handler> &table = route_table();
    string line;
    while (getline(cin, line)) {
        if (line.find_first_not_of(" \t\r\f\v") == string::npos) {
            continue;
        }
        try {
            Lexed lexed = lex_line(line);
            if (lexed.command == "EXIT" || lexed.command == "QUIT") {
                return 0;
            }
            map<string, Handler>::const_iterator found = table.find(lexed.command);
            if (found == table.end()) {
                throw EngineError(Status::Unknown);
            }
            vector<string> lines = found->second(engine, lexed);
            for (size_t index = 0; index < lines.size(); ++index) {
                cout << lines[index] << "\n";
            }
        } catch (const EngineError &error) {
            cout << "ERR " << status_code(error.status) << "\n";
        }
    }
    return 0;
}
