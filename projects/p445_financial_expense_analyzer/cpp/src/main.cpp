#include "app.hpp"

/* Command router and the stdin -> stdout execution loop. */

std::vector<std::string> dispatch(Store &store, std::vector<Action> &hist,
                                 const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    if (cmd == "ADD") {
        return add_expense(store, hist, tokens);
    }
    if (cmd == "UPD") {
        return update_expense(store, hist, tokens);
    }
    if (cmd == "DEL") {
        return delete_expense(store, hist, tokens);
    }
    if (cmd == "BUDGET") {
        return set_budget(store, hist, tokens);
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1u) {
            return {"ERR SYNTAX"};
        }
        return undo(store, hist);
    }
    if (cmd == "LIST") {
        return list_category(store, tokens);
    }
    if (cmd == "TOP") {
        return top_expenses(store, tokens);
    }
    if (cmd == "REPORT") {
        if (tokens.size() != 1u) {
            return {"ERR SYNTAX"};
        }
        return report(store);
    }
    if (cmd == "STATS") {
        if (tokens.size() != 1u) {
            return {"ERR SYNTAX"};
        }
        return stats(store);
    }
    return {"ERR SYNTAX"};
}

int run_loop(std::istream &in, std::ostream &out) {
    Store store;
    std::vector<Action> hist;
    std::string line;
    while (std::getline(in, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(store, hist, tokens);
        for (size_t i = 0; i < lines.size(); i += 1) {
            out << lines[i] << "\n";
        }
    }
    out.flush();
    return 0;
}

int main() {
    return run_loop(std::cin, std::cout);
}
