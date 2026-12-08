#include "../src/common.hpp"
using namespace std;
using namespace engine;

namespace {
struct RouteResult {
    vector<string> lines;
    bool stop = false;
};

string trim_text(const string &raw) {
    size_t begin = 0;
    size_t end = raw.size();
    while (begin < end && isspace(static_cast<unsigned char>(raw[begin])) != 0) {
        ++begin;
    }
    while (end > begin && isspace(static_cast<unsigned char>(raw[end - 1])) != 0) {
        --end;
    }
    return raw.substr(begin, end - begin);
}

string syntax_failure(const string &code, const string &detail) {
    return "ERR " + code + " " + detail;
}

vector<string> handle_eval(Registry &reg, const ParsedLine &line) {
    vector<string> lines;
    string extra;
    if (!lex_check_keys(line, {"pid"}, extra)) {
        lines.push_back(syntax_failure("SYNTAX", "key=" + extra));
        return lines;
    }
    const Arg *pid_arg = lex_find_arg(line, "pid");
    if (pid_arg == nullptr) {
        lines.push_back(met_render_stats(met_build_stats(reg)));
        return lines;
    }
    if (!lex_valid_id(pid_arg->value)) {
        lines.push_back(syntax_failure("BAD_ARG", "pid"));
        return lines;
    }
    Party *party = reg_find_party(reg, pid_arg->value);
    if (party == nullptr) {
        lines.push_back(syntax_failure("NOT_FOUND", "pid=" + pid_arg->value));
        return lines;
    }
    vector<const Character *> members = srch_resolve_members(reg, *party);
    if (members.empty()) {
        lines.push_back(syntax_failure("EMPTY", "pid=" + pid_arg->value));
        return lines;
    }
    lines.push_back(ops_render_eval(ops_score(*party, members)));
    return lines;
}

vector<string> handle_leaderboard(Registry &reg, const ParsedLine &line) {
    vector<string> lines;
    string extra;
    if (!lex_check_keys(line, {"k"}, extra)) {
        lines.push_back(syntax_failure("SYNTAX", "key=" + extra));
        return lines;
    }
    i64 limit = 0;
    if (!lex_int_arg(line, "k", limit) || limit < 1 || limit > kMaxTopK) {
        lines.push_back(syntax_failure("BAD_ARG", "k"));
        return lines;
    }
    vector<Entry> rows = srch_leaderboard(reg, limit);
    if (rows.empty()) {
        lines.push_back(syntax_failure("EMPTY", "parties"));
        return lines;
    }
    lines.push_back("OK LEADERBOARD k=" + to_string(limit) + " shown=" + to_string(rows.size()));
    for (size_t i = 0; i < rows.size(); ++i) {
        lines.push_back(met_render_rank(static_cast<int>(i) + 1, rows[i]));
    }
    return lines;
}

vector<string> handle_rollback(Registry &reg, Journal &journal, const ParsedLine &line) {
    vector<string> lines;
    string extra;
    if (!lex_check_keys(line, {"n"}, extra)) {
        lines.push_back(syntax_failure("SYNTAX", "key=" + extra));
        return lines;
    }
    i64 steps = 0;
    if (!lex_int_arg(line, "n", steps) || steps < 1 || steps > kMaxJournal) {
        lines.push_back(syntax_failure("BAD_ARG", "n"));
        return lines;
    }
    if (jrn_depth(journal) == 0) {
        lines.push_back(syntax_failure("EMPTY", "journal"));
        return lines;
    }
    int applied = jrn_rollback(journal, reg, static_cast<int>(steps));
    lines.push_back("OK ROLLBACK n=" + to_string(applied) + " seq=" + to_string(jrn_depth(journal)));
    return lines;
}

RouteResult dispatch(Registry &reg, Journal &journal, OpEngine &eng, const ParsedLine &line) {
    RouteResult route;
    if (line.cmd == "EXIT" || line.cmd == "QUIT") {
        if (!line.args.empty()) {
            route.lines.push_back(syntax_failure("SYNTAX", "exit_takes_no_args"));
        } else {
            route.stop = true;
        }
        return route;
    }
    if (line.cmd == "REGISTER") {
        route.lines.push_back(ops_register(eng, line).line);
    } else if (line.cmd == "UPDATE") {
        route.lines.push_back(ops_update(eng, line).line);
    } else if (line.cmd == "REMOVE") {
        route.lines.push_back(ops_remove(eng, line).line);
    } else if (line.cmd == "FORM") {
        route.lines.push_back(ops_form(eng, line).line);
    } else if (line.cmd == "EVAL") {
        route.lines = handle_eval(reg, line);
    } else if (line.cmd == "LEADERBOARD") {
        route.lines = handle_leaderboard(reg, line);
    } else if (line.cmd == "ROLLBACK") {
        route.lines = handle_rollback(reg, journal, line);
    } else {
        route.lines.push_back(syntax_failure("UNKNOWN", "cmd=" + line.cmd));
    }
    return route;
}
}  // namespace

int main(void) {
    Registry reg;
    Journal journal;
    OpEngine eng{&reg, &journal};
    string raw;
    while (getline(cin, raw)) {
        string text = trim_text(raw);
        if (text.empty()) {
            continue;
        }
        ParsedLine line = lex_parse_line(text);
        if (!line.error.empty()) {
            cout << line.error << "\n";
            continue;
        }
        if (line.cmd.empty()) {
            continue;
        }
        RouteResult route = dispatch(reg, journal, eng, line);
        for (size_t i = 0; i < route.lines.size(); ++i) {
            cout << route.lines[i] << "\n";
        }
        if (route.stop) {
            return 0;
        }
    }
    return 0;
}
