#include "common.hpp"
using namespace std;
using namespace engine;

static vector<string> handle_report(OperationEngine& engine, const Args& args) {
    string bad = check_keys(args, {"scope", "patient", "k", "condition"},
        {"scope"});
    if (!bad.empty()) return {bad};
    TextArg scope = read_text(args, "scope", true);
    if (!scope.ok) return {scope.error};
    if (scope.value == "patient") {
        string strict = check_keys(args, {"scope", "patient"},
            {"scope", "patient"});
        if (!strict.empty()) return {strict};
        TextArg patient = read_text(args, "patient", true);
        if (!patient.ok) return {patient.error};
        Stats stats = summarize(engine.registry(), patient.value);
        if (!stats.found) return {"ERR NOT_FOUND"};
        if (stats.empty) return {"ERR EMPTY"};
        vector<string> alerts = engine.alerts_for(patient.value);
        return {format_patient_report(patient.value, stats, alerts.size())};
    }
    if (scope.value == "leaderboard") {
        Args subset = args;
        subset.erase("scope");
        return handle_leaderboard(engine.registry(), subset);
    }
    return {"ERR ARG"};
}

static pair<vector<string>, bool> dispatch(OperationEngine& engine,
        const Args& args, const string& command) {
    if (command == "DEFINE") return {vector<string>{engine.define(args)}, false};
    if (command == "ENROLL") return {vector<string>{engine.enroll(args)}, false};
    if (command == "LOG") {
        return {vector<string>{engine.log_session(args)}, false};
    }
    if (command == "FILTER") return {handle_filter(engine.registry(), args), false};
    if (command == "REPORT") return {handle_report(engine, args), false};
    if (command == "ROLLBACK") {
        string bad = check_keys(args, {"steps"}, {"steps"});
        if (!bad.empty()) return {vector<string>{bad}, false};
        IntArg steps = read_int(args, "steps", true, 0, 1, 50);
        if (!steps.ok) return {vector<string>{steps.error}, false};
        return {vector<string>{engine.journal().rollback(engine.registry(),
            steps.value)}, false};
    }
    if (command == "EXIT" || command == "QUIT") return {vector<string>{}, true};
    return {vector<string>{"ERR UNKNOWN"}, false};
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engine(registry, journal);
    string raw;
    while (getline(cin, raw)) {
        ParsedLine parsed = lex_line(raw);
        if (!parsed.has_command) {
            if (!parsed.error.empty()) cout << parsed.error << "\n";
            continue;
        }
        pair<vector<string>, bool> result;
        try {
            result = dispatch(engine, parsed.args, parsed.command);
        } catch (...) {
            result = {vector<string>{"ERR STATE"}, false};
        }
        for (const string& line : result.first) cout << line << "\n";
        if (result.second) break;
    }
    return 0;
}
