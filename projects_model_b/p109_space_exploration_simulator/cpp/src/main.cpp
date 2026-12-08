#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct CommandResult {
    vector<string> lines;
    bool stop;
};

CommandResult handle_scan(const vector<string> &tokens, const Registry &registry) {
    if (tokens[0] == "FILTER") {
        if (tokens.size() != 4) return {{"ERR ARG"}, false};
        Field field;
        Compare op;
        if (!lex::parse_field(tokens[1], field) || !lex::parse_op(tokens[2], op)) {
            return {{"ERR SYNTAX"}, false};
        }
        ParsedInt parsed = lex::parse_int(tokens[3], 0, 2000);
        if (!parsed.ok) {
            return {{parsed.error == Status::Range ? "ERR RANGE" : "ERR SYNTAX"}, false};
        }
        auto rows = srch::filter(registry, field, op, parsed.value);
        string line = "OK FILTER " + to_string(rows.size());
        for (const Planet *planet : rows) line += " " + planet->pid;
        return {{line}, false};
    }
    if (tokens.size() != 3) return {{"ERR ARG"}, false};
    Field field;
    if (!lex::parse_field(tokens[1], field)) return {{"ERR SYNTAX"}, false};
    ParsedInt parsed = lex::parse_int(tokens[2], 1, 20);
    if (!parsed.ok) {
        return {{parsed.error == Status::Range ? "ERR RANGE" : "ERR SYNTAX"}, false};
    }
    auto rows = srch::leaderboard(registry, field, parsed.value);
    string line = "OK LEADERBOARD " + to_string(rows.size());
    for (const Planet *planet : rows) {
        line += " " + planet->pid + "=" + to_string(dom::field_value(*planet, field));
    }
    return {{line}, false};
}

CommandResult dispatch(const vector<string> &tokens, Operations &operations,
                       Registry &registry) {
    const string &command = tokens[0];
    if (command == "EXIT" || command == "QUIT") return {{}, true};
    if (command == "REGISTER") return {{operations.register_colony(tokens)}, false};
    if (command == "UPGRADE") return {{operations.upgrade(tokens)}, false};
    if (command == "REMOVE") return {{operations.remove(tokens)}, false};
    if (command == "ROLLBACK") return {{operations.rollback(tokens)}, false};
    if (command == "FILTER" || command == "LEADERBOARD") {
        return handle_scan(tokens, registry);
    }
    if (command == "REPORT") {
        if (tokens.size() != 1) return {{"ERR ARG"}, false};
        return {met::report_lines(registry), false};
    }
    return {{"ERR COMMAND"}, false};
}
}

int main() {
    Registry registry;
    Journal journal(registry);
    Operations operations(registry, journal);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = lex::tokenize(line);
        if (tokens.empty()) continue;
        CommandResult result = dispatch(tokens, operations, registry);
        for (const string &output : result.lines) cout << output << '\n';
        if (result.stop) break;
    }
    return 0;
}
