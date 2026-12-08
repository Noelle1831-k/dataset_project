#include "common.hpp"

#include <iostream>

using namespace std;

namespace engine {

CalculatorCli::CalculatorCli() : metrics_(engine_.registry()) {}

std::vector<std::string> CalculatorCli::handle_filter(const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return out_err("SYNTAX");
    }
    if (!srch_is_kind(tokens[1])) {
        return out_err("BAD_KIND");
    }
    if (tokens[2] != SCOPE_ALL && !dom_is_status(tokens[2])) {
        return out_err("BAD_ARG");
    }
    bool known = false;
    for (const std::string &op : COMPARATORS) {
        if (tokens[3] == op) {
            known = true;
        }
    }
    if (!known) {
        return out_err("BAD_OP");
    }
    i64 target = 0;
    if (!lex_parse_int(tokens[4], VALUE_LIMIT, target)) {
        return out_err("BAD_VALUE");
    }
    return srch_render_filter(srch_filter(engine_.registry(), tokens[1], tokens[2], tokens[3], target));
}

std::vector<std::string> CalculatorCli::handle_leaderboard(const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return out_err("SYNTAX");
    }
    if (!srch_is_kind(tokens[2])) {
        return out_err("BAD_KIND");
    }
    i64 limit = 0;
    if (!lex_parse_uint(tokens[1], 100, limit)) {
        return out_err("BAD_ARG");
    }
    return srch_render_leaderboard(srch_leaderboard(engine_.registry(), limit, tokens[2]));
}

std::vector<std::string> CalculatorCli::handle_report(const std::vector<std::string> &tokens) {
    if (tokens.size() > 2) {
        return out_err("SYNTAX");
    }
    const std::string kind = tokens.size() == 1 ? SCOPE_ALL : tokens[1];
    if (!srch_is_kind(kind)) {
        return out_err("BAD_KIND");
    }
    return metrics_.report(kind);
}

std::vector<std::string> CalculatorCli::handle_inspect(const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return out_err("SYNTAX");
    }
    i64 rid = 0;
    if (!lex_parse_uint(tokens[1], 1000000000LL, rid)) {
        return out_err("BAD_ARG");
    }
    return met_render_inspect(engine_.registry().get(rid));
}

bool CalculatorCli::dispatch(const std::vector<std::string> &tokens, std::vector<std::string> &out) {
    std::string word = tokens[0];
    for (char &ch : word) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    if (word == "EXIT" || word == "QUIT") {
        return false;
    }
    if (word == "REGISTER") {
        out = engine_.handle_register(tokens);
    } else if (word == "UPDATE") {
        out = engine_.handle_update(tokens);
    } else if (word == "REMOVE") {
        out = engine_.handle_remove(tokens);
    } else if (word == "ROLLBACK") {
        out = engine_.handle_rollback(tokens);
    } else if (word == "FILTER") {
        out = handle_filter(tokens);
    } else if (word == "LEADERBOARD") {
        out = handle_leaderboard(tokens);
    } else if (word == "REPORT") {
        out = handle_report(tokens);
    } else if (word == "INSPECT") {
        out = handle_inspect(tokens);
    } else {
        out = out_err("UNKNOWN_CMD");
    }
    return true;
}

}  // namespace engine

int main() {
    using namespace engine;
    CalculatorCli cli;
    std::vector<std::string> output;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        const Status status = lex_tokenize(line, tokens);
        if (status == Status::Empty) {
            continue;
        }
        if (status == Status::BadArg) {
            output.push_back("ERR SYNTAX");
            continue;
        }
        std::vector<std::string> block;
        if (!cli.dispatch(tokens, block)) {
            break;
        }
        for (const std::string &piece : block) {
            output.push_back(piece);
        }
    }
    for (const std::string &piece : output) {
        std::cout << piece << "\n";
    }
    return 0;
}
