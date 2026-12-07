#include "app.hpp"

std::string run_history(const Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 1) {
        return "ERR SYNTAX";
    }
    long long parsed = 0;
    std::string code = check_amount(tokens[1], 50, parsed);
    if (code != "OK") {
        return code;
    }
    int limit = static_cast<int>(parsed);
    if (limit < 1) {
        return "ERR RANGE";
    }
    std::vector<HistView> rows = recent(ledger, limit);
    if (rows.empty()) {
        return "NONE";
    }
    std::string out;
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (i > 0) {
            out += "\n";
        }
        out += "H " + std::to_string(rows[i].seq);
        out += " " + rows[i].kind + " " + rows[i].key;
    }
    return out;
}

std::string run_undo(Ledger &ledger, const std::vector<std::string> &tokens) {
    if (arity(tokens) != 0) {
        return "ERR SYNTAX";
    }
    std::string kind;
    std::string key;
    if (!undo_last(ledger, kind, key)) {
        return "ERR EMPTY";
    }
    return "UNDO " + kind + " " + key;
}

std::string dispatch(Ledger &ledger, const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    if (cmd == "ADD") {
        return do_add(ledger, tokens);
    }
    if (cmd == "UPDATE") {
        return do_update(ledger, tokens);
    }
    if (cmd == "DEL") {
        return do_del(ledger, tokens);
    }
    if (cmd == "GOAL") {
        return do_goal(ledger, tokens);
    }
    if (cmd == "QUERY") {
        return run_query(ledger, tokens);
    }
    if (cmd == "RANK") {
        return run_rank(ledger, tokens);
    }
    if (cmd == "STATS") {
        return run_stats(ledger, tokens);
    }
    if (cmd == "HISTORY") {
        return run_history(ledger, tokens);
    }
    if (cmd == "UNDO") {
        return run_undo(ledger, tokens);
    }
    return "ERR UNKNOWN";
}

std::string execute(const std::string &text, Ledger &ledger) {
    std::string out;
    std::istringstream stream(text);
    std::string line;
    while (std::getline(stream, line)) {
        std::vector<std::string> tokens = split_tokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::string result = dispatch(ledger, tokens);
        if (!out.empty()) {
            out += "\n";
        }
        out += result;
    }
    return out;
}

int main(void) {
    std::ostringstream buffer;
    buffer << std::cin.rdbuf();
    Ledger ledger;
    ledger.seq = 0;
    std::string out = execute(buffer.str(), ledger);
    if (!out.empty()) {
        std::cout << out << "\n";
    }
    return 0;
}
