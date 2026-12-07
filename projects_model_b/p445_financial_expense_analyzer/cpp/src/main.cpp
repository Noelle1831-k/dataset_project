#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

CommandResult line_error(const string &error) {
    return CommandResult{{error}, false};
}

CommandResult command_result(const vector<string> &lines) {
    return CommandResult{lines, false};
}

string arity_error(const vector<Token> &tokens, size_t exact) {
    if (tokens.size() < exact) {
        return "ERR SYNTAX";
    }
    if (tokens.size() > exact) {
        return "ERR TOO_MANY";
    }
    return "";
}

CommandResult handle_report(OperationEngine &engine, const vector<Token> &tokens) {
    if (tokens.size() < 2) {
        return line_error("ERR SYNTAX");
    }
    string mode = tokens[1].text;
    MetricsCalculator metrics(engine.registry);
    if (mode == "SUMMARY") {
        if (tokens.size() > 2) {
            return line_error("ERR TOO_MANY");
        }
        return command_result(metrics.summary());
    }
    if (mode == "CATEGORY") {
        if (tokens.size() < 3) {
            return line_error("ERR SYNTAX");
        }
        if (tokens.size() > 3) {
            return line_error("ERR TOO_MANY");
        }
        if (!lex_valid_category(tokens[2].text)) {
            return line_error("ERR BAD_CATEGORY");
        }
        vector<string> names = engine.registry.names();
        if (find(names.begin(), names.end(), tokens[2].text) == names.end()) {
            return line_error("ERR NOT_FOUND");
        }
        return command_result(metrics.category(tokens[2].text));
    }
    if (mode == "TOP") {
        if (tokens.size() < 3) {
            return line_error("ERR SYNTAX");
        }
        if (tokens.size() > 3) {
            return line_error("ERR TOO_MANY");
        }
        IntResult limit = lex_positive(tokens[2], kTopMax, "ERR BAD_K");
        if (!limit.ok) {
            return line_error(limit.error);
        }
        if (limit.value == 0) {
            return line_error("ERR EMPTY");
        }
        return command_result(met_render_top(engine.registry, limit.value));
    }
    return line_error("ERR BAD_MODE");
}

}  // namespace

namespace engine {

CommandResult route_line(OperationEngine &engine, const string &line) {
    vector<Token> tokens = lex_tokenize(line);
    if (tokens.empty()) {
        return CommandResult{};
    }
    string command = tokens[0].text;
    if (command == "EXIT" || command == "QUIT") {
        if (tokens.size() > 1) {
            return line_error("ERR TOO_MANY");
        }
        return CommandResult{{"BYE"}, true};
    }
    if (command == "BUDGET") {
        string error = arity_error(tokens, 3);
        if (!error.empty()) {
            return line_error(error);
        }
        if (!lex_valid_category(tokens[1].text)) {
            return line_error("ERR BAD_CATEGORY");
        }
        IntResult limit = lex_positive(tokens[2], kLimitMax, "ERR BAD_LIMIT");
        if (!limit.ok) {
            return line_error(limit.error);
        }
        vector<string> lines;
        error = engine.set_budget(tokens[1].text, limit.value, lines);
        return error.empty() ? command_result(lines) : line_error(error);
    }
    if (command == "REGISTER") {
        string error = arity_error(tokens, 5);
        if (!error.empty()) {
            return line_error(error);
        }
        if (!lex_valid_ident(tokens[1].text)) {
            return line_error("ERR BAD_ID");
        }
        if (!lex_valid_category(tokens[2].text)) {
            return line_error("ERR BAD_CATEGORY");
        }
        IntResult amount = lex_positive(tokens[3], kAmountMax, "ERR BAD_AMOUNT");
        if (!amount.ok) {
            return line_error(amount.error);
        }
        IntResult day = lex_int(tokens[4], kDayMin, kDayMax, "ERR BAD_DAY");
        if (!day.ok) {
            return line_error(day.error);
        }
        vector<string> lines;
        error = engine.register_expense(tokens[1].text, tokens[2].text,
                                        amount.value, static_cast<int>(day.value), lines);
        return error.empty() ? command_result(lines) : line_error(error);
    }
    if (command == "UPDATE") {
        string error = arity_error(tokens, 4);
        if (!error.empty()) {
            return line_error(error);
        }
        if (!lex_valid_ident(tokens[1].text)) {
            return line_error("ERR BAD_ID");
        }
        IntResult amount = lex_positive(tokens[2], kAmountMax, "ERR BAD_AMOUNT");
        if (!amount.ok) {
            return line_error(amount.error);
        }
        IntResult day = lex_int(tokens[3], kDayMin, kDayMax, "ERR BAD_DAY");
        if (!day.ok) {
            return line_error(day.error);
        }
        vector<string> lines;
        error = engine.update_expense(tokens[1].text, amount.value,
                                      static_cast<int>(day.value), lines);
        return error.empty() ? command_result(lines) : line_error(error);
    }
    if (command == "REMOVE") {
        string error = arity_error(tokens, 2);
        if (!error.empty()) {
            return line_error(error);
        }
        if (!lex_valid_ident(tokens[1].text)) {
            return line_error("ERR BAD_ID");
        }
        vector<string> lines;
        error = engine.remove_expense(tokens[1].text, lines);
        return error.empty() ? command_result(lines) : line_error(error);
    }
    if (command == "ROLLBACK") {
        string error = arity_error(tokens, 2);
        if (!error.empty()) {
            return line_error(error);
        }
        IntResult steps = lex_positive(tokens[1], static_cast<i64>(engine.journal.size()),
                                       "ERR BAD_STEPS");
        if (!steps.ok) {
            return line_error(steps.error);
        }
        vector<string> lines;
        error = engine.rollback(steps.value, lines);
        return error.empty() ? command_result(lines) : line_error(error);
    }
    if (command == "REPORT") {
        return handle_report(engine, tokens);
    }
    return line_error("ERR UNKNOWN_COMMAND");
}

void run_engine(istream &input, ostream &output) {
    OperationEngine engine;
    string physical;
    bool stopped = false;
    while (!stopped && getline(input, physical)) {
        CommandResult result;
        try {
            result = route_line(engine, physical);
        } catch (const exception &) {
            result = line_error("ERR SYNTAX");
        }
        for (const string &line : result.lines) {
            output << line << '\n';
        }
        stopped = result.stop;
    }
}

}  // namespace engine

int main() {
    engine::run_engine(cin, cout);
    return 0;
}
