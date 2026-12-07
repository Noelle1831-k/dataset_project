#include "common.hpp"

using namespace std;
using namespace engine;

static string errLine(const string& code, const string& field = "") {
    return field.empty() ? "ERR " + code : "ERR " + code + " " + field;
}

static string handleMutation(Operations& operations, const vector<string>& tokens) {
    const string& command = tokens[0];
    if (command == "BUDGET") {
        if (tokens.size() != 3) {
            return errLine("SYNTAX");
        }
        if (!lexValidPeriod(tokens[1])) {
            return errLine("RANGE", "period");
        }
        i64 limit = 0;
        if (!lexParseInteger(tokens[2], limit)) {
            return errLine("TYPE", "limit");
        }
        if (!lexInRange(limit, 0, MAX_CENTS)) {
            return errLine("RANGE", "limit");
        }
        return operations.setBudget(tokens[1], limit);
    }
    if (command == "ADD") {
        if (tokens.size() != 7) {
            return errLine("SYNTAX");
        }
        i64 ident = 0;
        if (!lexParseInteger(tokens[1], ident)) {
            return errLine("TYPE", "id");
        }
        if (!lexInRange(ident, 1, MAX_ID)) {
            return errLine("RANGE", "id");
        }
        if (!lexValidPeriod(tokens[2])) {
            return errLine("RANGE", "period");
        }
        string category;
        if (!lexNormalizeCategory(tokens[3], category)) {
            return errLine("RANGE", "category");
        }
        i64 amount = 0;
        if (!lexParseInteger(tokens[4], amount)) {
            return errLine("TYPE", "amount");
        }
        if (!lexInRange(amount, 0, MAX_CENTS)) {
            return errLine("RANGE", "amount");
        }
        i64 day = 0;
        if (!lexParseInteger(tokens[5], day)) {
            return errLine("TYPE", "day");
        }
        if (!lexInRange(day, 1, 31)) {
            return errLine("RANGE", "day");
        }
        i64 essential = 0;
        if (!lexParseInteger(tokens[6], essential)) {
            return errLine("TYPE", "essential");
        }
        if (essential != 0 && essential != 1) {
            return errLine("RANGE", "essential");
        }
        return operations.add(
            domMakeExpense(ident, tokens[2], category, amount, day, essential));
    }
    if (command == "UPDATE") {
        if (tokens.size() != 6) {
            return errLine("SYNTAX");
        }
        i64 ident = 0;
        if (!lexParseInteger(tokens[1], ident)) {
            return errLine("TYPE", "id");
        }
        if (!lexInRange(ident, 1, MAX_ID)) {
            return errLine("RANGE", "id");
        }
        i64 amount = 0;
        if (!lexParseInteger(tokens[2], amount)) {
            return errLine("TYPE", "amount");
        }
        if (!lexInRange(amount, 0, MAX_CENTS)) {
            return errLine("RANGE", "amount");
        }
        i64 day = 0;
        if (!lexParseInteger(tokens[3], day)) {
            return errLine("TYPE", "day");
        }
        if (!lexInRange(day, 1, 31)) {
            return errLine("RANGE", "day");
        }
        string category;
        if (!lexNormalizeCategory(tokens[4], category)) {
            return errLine("RANGE", "category");
        }
        i64 essential = 0;
        if (!lexParseInteger(tokens[5], essential)) {
            return errLine("TYPE", "essential");
        }
        if (essential != 0 && essential != 1) {
            return errLine("RANGE", "essential");
        }
        return operations.update(ident, amount, day, category, essential);
    }
    if (command == "REMOVE") {
        if (tokens.size() != 2) {
            return errLine("SYNTAX");
        }
        i64 ident = 0;
        if (!lexParseInteger(tokens[1], ident)) {
            return errLine("TYPE", "id");
        }
        if (!lexInRange(ident, 1, MAX_ID)) {
            return errLine("RANGE", "id");
        }
        return operations.remove(ident);
    }
    return errLine("SYNTAX");
}

static vector<string> handleFilter(const Registry& registry, const vector<string>& tokens) {
    if (tokens.size() < 2) {
        return {errLine("SYNTAX")};
    }
    if (!lexValidPeriod(tokens[1])) {
        return {errLine("RANGE", "period")};
    }
    vector<string> optionTokens(tokens.begin() + 2, tokens.end());
    FilterOptions options;
    string bad;
    if (!lexParseFilterOptions(optionTokens, options, bad)) {
        return {bad == "SYNTAX" ? errLine("SYNTAX") : errLine("ARG", bad)};
    }
    if (options.hasMin && !lexInRange(options.min, 0, MAX_CENTS)) {
        return {errLine("RANGE", "min")};
    }
    if (options.hasMax && !lexInRange(options.max, 0, MAX_CENTS)) {
        return {errLine("RANGE", "max")};
    }
    if (options.hasMin && options.hasMax && options.min > options.max) {
        return {errLine("RANGE", "range")};
    }
    if (options.hasLimit && !lexInRange(options.limit, 1, MAX_FILTER_LIMIT)) {
        return {errLine("RANGE", "limit")};
    }
    return searchFilter(registry, tokens[1], options);
}

Routed engine::routeCommand(const vector<string>& tokens, Operations& operations,
                            Registry& registry, Journal& journal) {
    const string& command = tokens[0];
    if (command == "BUDGET" || command == "ADD" || command == "UPDATE" ||
        command == "REMOVE") {
        return {{handleMutation(operations, tokens)}, false};
    }
    if (command == "FILTER") {
        return {handleFilter(registry, tokens), false};
    }
    if (command == "REPORT") {
        if (tokens.size() != 2) {
            return {{errLine("SYNTAX")}, false};
        }
        if (!lexValidPeriod(tokens[1])) {
            return {{errLine("RANGE", "period")}, false};
        }
        return {metReport(registry, tokens[1]), false};
    }
    if (command == "ROLLBACK") {
        if (tokens.size() != 2) {
            return {{errLine("SYNTAX")}, false};
        }
        i64 steps = 0;
        if (!lexParseInteger(tokens[1], steps)) {
            return {{errLine("TYPE", "steps")}, false};
        }
        if (!lexInRange(steps, 1, MAX_STEPS)) {
            return {{errLine("RANGE", "steps")}, false};
        }
        return {journal.rollback(registry, steps).lines, false};
    }
    if (command == "EXIT" || command == "QUIT") {
        return {{}, true};
    }
    return {{errLine("SYNTAX")}, false};
}

int engine::run(istream& input, ostream& output) {
    Registry registry;
    Journal journal;
    Operations operations(registry, journal);
    string line;
    while (getline(input, line)) {
        vector<string> tokens = lexTokenize(line);
        if (tokens.empty()) {
            continue;
        }
        Routed routed = routeCommand(tokens, operations, registry, journal);
        for (const string& rendered : routed.lines) {
            output << rendered << '\n';
        }
        if (routed.stop) {
            break;
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    return engine::run(cin, cout);
}
