#include "common.hpp"

using namespace std;

namespace engine {
namespace {

bool known_key(const string &key) {
    return key == "category" || key == "day_min" || key == "day_max" ||
           key == "min_cents" || key == "max_cents" || key == "horizon";
}

}  // namespace

Scope parse_scope(const vector<string> &args) {
    Scope scope = default_scope();
    vector<string> seen;
    for (const string &token : args) {
        string key;
        string value;
        decode_pair(token, key, value);
        bool duplicate = false;
        for (const string &item : seen) {
            if (item == key) {
                duplicate = true;
            }
        }
        if (duplicate || !known_key(key)) {
            throw ProtocolError{"BAD_KEY"};
        }
        seen.push_back(key);
        if (key == "category") {
            scope.has_category = true;
            scope.category = decode_category(value);
        } else if (key == "day_min") {
            scope.day_min = decode_int(value, DAY_MIN, DAY_MAX, "BAD_DAY");
        } else if (key == "day_max") {
            scope.day_max = decode_int(value, DAY_MIN, DAY_MAX, "BAD_DAY");
        } else if (key == "min_cents") {
            scope.min_cents = decode_int(value, 0, AMOUNT_MAX, "BAD_AMOUNT");
        } else if (key == "max_cents") {
            scope.max_cents = decode_int(value, 0, AMOUNT_MAX, "BAD_AMOUNT");
        } else {
            scope.horizon = decode_int(value, HORIZON_MIN, HORIZON_MAX, "BAD_NUMBER");
        }
    }
    if (scope.day_min > scope.day_max || scope.min_cents > scope.max_cents) {
        throw ProtocolError{"BAD_RANGE"};
    }
    return scope;
}

vector<string> build_report(const Registry &reg, const Scope &scope) {
    vector<Expense> rows = srch_filter(reg, scope);
    Summary summary = met_summarize(rows);
    vector<string> names;
    if (scope.has_category) {
        names.push_back(scope.category);
    } else {
        names = reg_categories(reg);
    }
    vector<string> blocks;
    i64 budget_total = 0;
    i64 spent_total = 0;
    for (const string &name : names) {
        i64 spent = 0;
        for (const Expense &rec : rows) {
            if (rec.category == name) {
                spent += rec.cents;
            }
        }
        i64 budget = reg_budget_of(reg, name);
        budget_total += budget;
        spent_total += spent;
        for (const string &line : ops_policy_lines(name, spent, budget)) {
            blocks.push_back(line);
        }
    }
    i64 basis = srch_scan_days(rows);
    i64 projected = basis == 0 ? 0 : summary.total * scope.horizon / basis;
    Rollup rollup;
    rollup.spend = spent_total;
    rollup.budget = budget_total;
    rollup.remaining = max<i64>(0, budget_total - spent_total);
    rollup.util = budget_total <= 0 ? 0 : spent_total * 10000 / budget_total;
    return met_render_report(scope, summary, blocks, names.size(), rollup, basis, projected);
}

int run_cli(istream &in, ostream &out) {
    Registry reg{};
    Journal jrn;
    Engine engine{&reg, &jrn};
    string line;
    while (getline(in, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty() || tokens[0][0] == '#') {
            continue;
        }
        try {
            string verb = parse_verb(tokens);
            if (verb == "EXIT" || verb == "QUIT") {
                break;
            }
            vector<string> lines;
            if (verb == "REGISTER") {
                ops_register(engine, tokens, lines);
            } else if (verb == "UPDATE") {
                ops_update(engine, tokens, lines);
            } else if (verb == "REMOVE") {
                ops_remove(engine, tokens, lines);
            } else if (verb == "BUDGET") {
                ops_budget(engine, tokens, lines);
            } else if (verb == "ROLLBACK") {
                ops_rollback(engine, tokens, lines);
            } else if (verb == "REPORT") {
                vector<string> args(tokens.begin() + 1, tokens.end());
                lines = build_report(reg, parse_scope(args));
            } else {
                expect_arity(tokens, 2);
                i64 k = decode_int(tokens[1], 1, K_MAX, "BAD_RANGE");
                lines = met_render_leaderboard(srch_rank(reg, k), k);
            }
            for (const string &item : lines) {
                out << item << "\n";
            }
        } catch (const ProtocolError &err) {
            out << "ERR " << err.code << "\n";
        } catch (...) {
            out << "ERR INTERNAL\n";
        }
    }
    return 0;
}

}  // namespace engine

int main() {
    return engine::run_cli(std::cin, std::cout);
}
