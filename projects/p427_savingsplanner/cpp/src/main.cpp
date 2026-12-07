#include <iostream>
#include "app.hpp"

std::vector<std::string> dispatch(Store &store, History &hist, const std::string &cmd,
                                  const std::vector<std::string> &args) {
    if (cmd == "OPEN") {
        if (args.size() != 3) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        if (!valid_id(args[0]) || !valid_name(args[1])) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        ParseResult parsed = parse_integer(args[2]);
        if (!parsed.ok || parsed.value < 0 || parsed.value > MONEY_LIMIT) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return open_account(store, hist, args[0], args[1], parsed.value);
    }
    if (cmd == "DEPOSIT" || cmd == "WITHDRAW") {
        if (args.size() != 2) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        if (!valid_id(args[0])) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        ParseResult parsed = parse_positive(args[1]);
        if (!parsed.ok || parsed.value > MONEY_LIMIT) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        if (cmd == "DEPOSIT") {
            return deposit(store, hist, args[0], parsed.value);
        }
        return withdraw(store, hist, args[0], parsed.value);
    }
    if (cmd == "SETGOAL") {
        if (args.size() != 2) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        if (!valid_id(args[0])) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        ParseResult parsed = parse_integer(args[1]);
        if (!parsed.ok || parsed.value < 0 || parsed.value > MONEY_LIMIT) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return set_goal(store, hist, args[0], parsed.value);
    }
    if (cmd == "UNDO") {
        if (args.size() != 0) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return undo_last(store, hist);
    }
    if (cmd == "TOP") {
        if (args.size() != 1) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        ParseResult parsed = parse_positive(args[0]);
        if (!parsed.ok) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return render_top(store, parsed.value);
    }
    if (cmd == "QUERY") {
        if (args.size() != 1) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        if (args[0] != "-" && !valid_id(args[0])) {
            return std::vector<std::string>{"ERR ARGS"};
        }
        return query_accounts(store, args[0]);
    }
    if (cmd == "REPORT") {
        if (args.size() != 0) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return report_lines(store);
    }
    if (cmd == "STATS") {
        if (args.size() != 0) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return stats_lines(store);
    }
    return std::vector<std::string>{"ERR SYNTAX"};
}

std::vector<std::string> run(std::vector<std::string> &lines) {
    Store store;
    History hist;
    std::vector<std::string> out;
    for (std::size_t i = 0; i < lines.size(); i += 1) {
        std::vector<std::string> tokens = tokenize(lines[i]);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" || tokens[0] == "EOF") {
            break;
        }
        std::vector<std::string> args(tokens.begin() + 1, tokens.end());
        std::vector<std::string> produced = dispatch(store, hist, tokens[0], args);
        for (std::size_t j = 0; j < produced.size(); j += 1) {
            out.push_back(produced[j]);
        }
    }
    return out;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    std::vector<std::string> out = run(lines);
    for (std::size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
