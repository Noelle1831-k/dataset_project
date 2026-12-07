#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
bool blank_line(const string &line) {
    for (char letter : line) {
        if (!isspace(static_cast<unsigned char>(letter))) {
            return false;
        }
    }
    return true;
}

Outcome fail(const string &code) {
    return Outcome{false, code, ""};
}

Outcome pass(const string &text) {
    return Outcome{true, "", text};
}

bool fields_ok(const map<string, string> &values,
               const vector<string> &required,
               const vector<string> &optional, Outcome &outcome) {
    string error;
    if (!lex_check(values, required, optional, error)) {
        outcome = fail(error);
        return false;
    }
    return true;
}

Outcome dispatch(const Parsed &parsed, Context &context) {
    const map<string, string> &values = parsed.values;
    if (parsed.command == "DEFINE") {
        Outcome outcome;
        if (!fields_ok(values, {"id", "instrument", "tempo", "steps"}, {}, outcome)) {
            return outcome;
        }
        i64 tempo = 0;
        i64 steps = 0;
        string problem = lex_integer(values.at("tempo"), 40, 240, tempo);
        if (problem.empty()) {
            problem = lex_integer(values.at("steps"), 4, 64, steps);
        }
        if (!problem.empty()) {
            return fail(problem);
        }
        return ops_define(context, values.at("id"), values.at("instrument"),
                          tempo, steps);
    }
    if (parsed.command == "PLACE") {
        Outcome outcome;
        if (!fields_ok(values, {"id", "step", "note", "vel"}, {}, outcome)) {
            return outcome;
        }
        i64 step = 0;
        i64 note = 0;
        i64 vel = 0;
        string problem = lex_integer(values.at("step"), 0, 63, step);
        if (problem.empty()) {
            problem = lex_integer(values.at("note"), 0, 127, note);
        }
        if (problem.empty()) {
            problem = lex_integer(values.at("vel"), 1, 127, vel);
        }
        if (!problem.empty()) {
            return fail(problem);
        }
        return ops_place(context, values.at("id"), step, note, vel);
    }
    if (parsed.command == "CLEAR") {
        Outcome outcome;
        if (!fields_ok(values, {"id", "step"}, {}, outcome)) {
            return outcome;
        }
        i64 step = 0;
        const string problem = lex_integer(values.at("step"), 0, 63, step);
        if (!problem.empty()) {
            return fail(problem);
        }
        return ops_clear(context, values.at("id"), step);
    }
    if (parsed.command == "UPDATE") {
        Outcome outcome;
        if (!fields_ok(values, {"id"}, {"tempo", "steps"}, outcome)) {
            return outcome;
        }
        if (values.count("tempo") == 0 && values.count("steps") == 0) {
            return fail("ARG");
        }
        i64 tempo = 0;
        i64 steps = 0;
        string problem;
        if (values.count("tempo") != 0) {
            problem = lex_integer(values.at("tempo"), 40, 240, tempo);
        }
        if (problem.empty() && values.count("steps") != 0) {
            problem = lex_integer(values.at("steps"), 4, 64, steps);
        }
        if (!problem.empty()) {
            return fail(problem);
        }
        return ops_update(context, values.at("id"), values.count("tempo") != 0,
                          tempo, values.count("steps") != 0, steps);
    }
    if (parsed.command == "FILTER") {
        Outcome outcome;
        if (!fields_ok(values, {}, {"instrument", "tempo_min", "tempo_max",
                                    "sort", "top"}, outcome)) {
            return outcome;
        }
        string instrument = values.count("instrument") ? values.at("instrument") : "all";
        string canonical;
        if (instrument != "all" && !dom_instrument(instrument, canonical)) {
            return fail("ARG");
        }
        i64 tempo_min = 40;
        i64 tempo_max = 240;
        string problem;
        if (values.count("tempo_min") != 0) {
            problem = lex_integer(values.at("tempo_min"), 0, 1000, tempo_min);
        }
        if (problem.empty() && values.count("tempo_max") != 0) {
            problem = lex_integer(values.at("tempo_max"), 0, 1000, tempo_max);
        }
        if (!problem.empty()) {
            return fail(problem);
        }
        if (tempo_min > tempo_max) {
            return fail("ARG");
        }
        const string mode = values.count("sort") ? values.at("sort") : "id";
        if (mode != "id" && mode != "tempo" && mode != "density" &&
            mode != "energy" && mode != "hits") {
            return fail("ARG");
        }
        i64 top = 100;
        if (values.count("top") != 0) {
            problem = lex_integer(values.at("top"), 0, 100, top);
            if (!problem.empty()) {
                return fail(problem);
            }
        }
        const vector<const Loop *> selected =
            srch_select(context, instrument, tempo_min, tempo_max, mode, top);
        return pass(met_join(met_filter(selected)));
    }
    if (parsed.command == "REPORT") {
        Outcome outcome;
        if (!fields_ok(values, {}, {"id"}, outcome)) {
            return outcome;
        }
        if (values.count("id") != 0) {
            const Loop *loop = reg_find(context, values.at("id"));
            if (loop == nullptr) {
                return fail("NOT_FOUND");
            }
            return pass(met_join(met_detail(*loop)));
        }
        return pass(met_join(met_aggregate(context)));
    }
    if (parsed.command == "ROLLBACK") {
        Outcome outcome;
        if (!fields_ok(values, {"n"}, {}, outcome)) {
            return outcome;
        }
        i64 count = 0;
        const string problem = lex_integer(values.at("n"), 1, 10000, count);
        if (!problem.empty()) {
            return fail(problem);
        }
        return jrn_rollback(context, count);
    }
    return fail("UNKNOWN_CMD");
}
}  // namespace

int main() {
    Context context;
    string line;
    while (getline(cin, line)) {
        if (blank_line(line)) {
            continue;
        }
        Parsed parsed = lex_parse(line);
        if (!parsed.ok) {
            cout << "ERR " << parsed.error << '\n';
            continue;
        }
        if (parsed.command == "EXIT" || parsed.command == "QUIT") {
            if (!parsed.values.empty()) {
                cout << "ERR SYNTAX\n";
                continue;
            }
            break;
        }
        Outcome outcome = dispatch(parsed, context);
        if (!outcome.ok) {
            cout << "ERR " << outcome.error << '\n';
            continue;
        }
        if (parsed.command == "DEFINE" || parsed.command == "PLACE" ||
            parsed.command == "CLEAR" || parsed.command == "UPDATE") {
            jrn_record(context);
        }
        cout << outcome.text << '\n';
    }
    return 0;
}
