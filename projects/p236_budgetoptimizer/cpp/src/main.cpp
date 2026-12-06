#include "app.hpp"

static std::string do_optimize(State &state, const std::vector<std::string> &toks) {
    long long target = 0;
    if (!to_cents(toks[1], target)) {
        return ERR_SYNTAX;
    }
    if (target <= 0) {
        return ERR_DOMAIN;
    }
    CutPlan plan = greedy_cut(collect_expenses(state), target);
    if (!plan.possible) {
        return "OPT IMPOSSIBLE " + std::to_string(plan.max_cut);
    }
    long long total = expense_total(state);
    std::string out = "OPT " + std::to_string(plan.chosen.size()) + " " +
                      std::to_string(plan.acc) + " " + std::to_string(total - plan.acc);
    for (std::size_t i = 0; i < plan.chosen.size(); ++i) {
        Entry &entry = plan.chosen[i];
        out += "\n" + entry.id + " " + entry.cat + " " + std::to_string(entry.cents);
    }
    return out;
}

std::string run_command(State &state, const std::string &line) {
    std::vector<std::string> toks = tokenize(line);
    if (toks.empty()) {
        return "";
    }
    const std::string &cmd = toks[0];
    if (!is_command(cmd)) {
        return ERR_SYNTAX;
    }
    if (arity_bad(cmd, toks.size())) {
        return ERR_ARGS;
    }
    if (cmd == "INCOME") {
        return do_income(state, toks);
    } else if (cmd == "EXPENSE") {
        return do_expense(state, toks);
    } else if (cmd == "DEL") {
        return do_del(state, toks);
    } else if (cmd == "SETGOAL") {
        return do_setgoal(state, toks);
    } else if (cmd == "LIST") {
        return do_list(state, toks);
    } else if (cmd == "REPORT") {
        return report(state);
    } else if (cmd == "OPTIMIZE") {
        return do_optimize(state, toks);
    } else if (cmd == "SUGGEST") {
        return suggest(state, toks);
    } else if (cmd == "UNDO") {
        return undo(state);
    }
    return stats(state);
}

int main() {
    State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        std::string result = run_command(state, line);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}
