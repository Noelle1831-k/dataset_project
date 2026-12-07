#include "app.hpp"

#include <iostream>

namespace {

const long long PLAN_LIMIT = 1000000;

std::string handle_plan(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return "ERR ARG";
    }
    const std::string &src = args[0];
    const std::string &dst = args[1];
    if (!is_code(src) || !is_code(dst)) {
        return "ERR ARG";
    }
    long long max_min = 0;
    long long budget = 0;
    int s1 = parse_bounded(args[2], 0, PLAN_LIMIT, max_min);
    int s2 = parse_bounded(args[3], 0, PLAN_LIMIT, budget);
    if (s1 == 1 || s2 == 1) {
        return "ERR ARG";
    }
    if (s1 == 2 || s2 == 2) {
        return "ERR RANGE";
    }
    return plan_trip(state, src, dst, max_min, budget);
}

std::string handle_rank(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR ARG";
    }
    std::string token = upper_copy(args[0]);
    std::string mode = token == "ALL" ? "ALL" : parse_mode(token);
    if (mode.empty()) {
        return "ERR MODE";
    }
    long long limit = 0;
    int status = parse_bounded(args[1], 0, PLAN_LIMIT, limit);
    if (status == 1) {
        return "ERR ARG";
    }
    if (status == 2) {
        return "ERR RANGE";
    }
    return rank_command(state, mode, limit);
}

std::string handle_stats(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR ARG";
    }
    std::string token = upper_copy(args[0]);
    std::string mode = token == "ALL" ? "ALL" : parse_mode(token);
    if (mode.empty()) {
        return "ERR MODE";
    }
    return stats_command(state, mode);
}

std::string handle_undo(Store &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARG";
    }
    return undo(state);
}

std::string handle_hist(Store &state, const std::vector<std::string> &args) {
    if (!args.empty()) {
        return "ERR ARG";
    }
    return state.history.describe();
}

std::string dispatch(Store &state, const std::vector<std::string> &tokens) {
    std::string cmd = upper_copy(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "ADD") {
        return add_route(state, args);
    }
    if (cmd == "UPD") {
        return update_route(state, args);
    }
    if (cmd == "DEL") {
        return delete_route(state, args);
    }
    if (cmd == "PLAN") {
        return handle_plan(state, args);
    }
    if (cmd == "RANK") {
        return handle_rank(state, args);
    }
    if (cmd == "STATS") {
        return handle_stats(state, args);
    }
    if (cmd == "UNDO") {
        return handle_undo(state, args);
    }
    if (cmd == "HIST") {
        return handle_hist(state, args);
    }
    return "ERR CMD";
}

}  // namespace

int main(void) {
    Store state;
    std::vector<std::string> output;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_copy(tokens[0]) == "QUIT") {
            break;
        }
        output.push_back(dispatch(state, tokens));
    }
    for (std::size_t index = 0; index < output.size(); ++index) {
        std::cout << output[index] << "\n";
    }
    return 0;
}
