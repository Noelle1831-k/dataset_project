#include "common.hpp"

#include <iostream>

using namespace std;
using namespace engine;

Result engine::handle_rollback(const vector<string>& tokens, Registry& reg, Journal& jrn) {
    i64 n = 1;
    if (tokens.size() > 1) {
        return fail("BAD_ARG");
    }
    if (tokens.size() == 1 && tokens[0].find('=') == string::npos) {
        if (!decode_int(tokens[0], n)) {
            return fail("BAD_INT");
        }
    } else if (tokens.size() == 1) {
        Pairs pairs = parse_pairs(tokens);
        if (!pairs.ok) {
            return fail(pairs.error);
        }
        string bad = reject_unknown_keys(pairs.values, vector<string>{"n"});
        if (!bad.empty()) {
            return fail(bad);
        }
        if (pairs.values.find("n") == pairs.values.end()) {
            return fail("MISSING_FIELD");
        }
        if (!decode_int(pairs.values.at("n"), n)) {
            return fail("BAD_INT");
        }
    }
    if (n < 1 || n > 99) {
        return fail("RANGE");
    }
    string error = jrn.rollback(reg, n);
    if (!error.empty()) {
        return fail(error);
    }
    return success({"OK ROLLED_BACK n=" + std::to_string(n) +
                    " journal=" + std::to_string(jrn.size())});
}

Result engine::handle_report(const Pairs& pairs, const Registry& reg) {
    string bad = reject_unknown_keys(pairs.values, vector<string>{"scope", "match"});
    if (!bad.empty()) {
        return fail(bad);
    }
    string scope = "all";
    auto scope_it = pairs.values.find("scope");
    if (scope_it != pairs.values.end()) {
        scope = normalize_word(scope_it->second);
    }
    if (scope == "all") {
        return report_all(reg);
    }
    if (scope != "match") {
        return fail("BAD_ARG");
    }
    if (pairs.values.find("match") == pairs.values.end()) {
        return fail("MISSING_FIELD");
    }
    if (!valid_id(pairs.values.at("match"))) {
        return fail("BAD_ARG");
    }
    string match_id = normalize_id(pairs.values.at("match"));
    const Match* match = reg.get(match_id);
    if (match == nullptr) {
        return fail("NOT_FOUND");
    }
    return report_match(reg, *match);
}

Result engine::execute(const vector<string>& tokens, Registry& reg, Journal& jrn) {
    string command = command_of(tokens);
    if (command == "EXIT" || command == "QUIT") {
        return success({"BYE"});
    }
    vector<string> rest(tokens.begin() + 1, tokens.end());
    if (command == "ROLLBACK") {
        return handle_rollback(rest, reg, jrn);
    }
    bool known = command == "REGISTER" || command == "RECORD" ||
                 command == "UPDATE" || command == "REMOVE" ||
                 command == "FILTER" || command == "REPORT";
    if (!known) {
        return fail("UNKNOWN_COMMAND");
    }
    Pairs pairs = parse_pairs(rest);
    if (!pairs.ok) {
        return fail(pairs.error);
    }
    if (command == "REPORT") {
        return handle_report(pairs, reg);
    }
    if (command == "REGISTER") {
        return engine::op_register(reg, jrn, pairs);
    }
    if (command == "RECORD") {
        return engine::op_record(reg, jrn, pairs);
    }
    if (command == "UPDATE") {
        return engine::op_update(reg, jrn, pairs);
    }
    if (command == "REMOVE") {
        return engine::op_remove(reg, jrn, pairs);
    }
    return engine::run_filter(reg, jrn, pairs);
}

vector<string> engine::run(const string& input) {
    Registry reg;
    Journal jrn;
    vector<string> output;
    istringstream stream(input);
    string raw;
    while (std::getline(stream, raw)) {
        ParsedLine parsed = tokenize(raw);
        if (!parsed.ok) {
            output.push_back("ERR " + parsed.error);
            continue;
        }
        if (parsed.tokens.empty()) {
            continue;
        }
        Result result = execute(parsed.tokens, reg, jrn);
        output.insert(output.end(), result.lines.begin(), result.lines.end());
        if (result.lines.size() == 1 && result.lines[0] == "BYE") {
            break;
        }
    }
    return output;
}

int engine::main_loop() {
    string raw;
    string input;
    while (std::getline(std::cin, raw)) {
        input += raw;
        input += '\n';
    }
    vector<string> lines = run(input);
    for (const string& line : lines) {
        std::cout << line << '\n';
    }
    return 0;
}

int main() {
    return engine::main_loop();
}
