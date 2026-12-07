#include "app.hpp"

std::vector<std::string> handle_line(MatchState &state, std::vector<MatchState> &stack,
                                     const std::string &line) {
    std::vector<std::string> tokens = split_line(line);
    std::vector<std::string> out;
    if (tokens.size() == 0) {
        return out;
    }
    std::string command = upper(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT") {
        return out;
    }
    if (command == "INIT") {
        std::string error = init_match(state, args);
        if (error != "") {
            out.push_back("ERR " + error);
            return out;
        }
        reset_history(stack);
        return out;
    }
    if (command == "SIGN") {
        std::string error = sign_player(state, args);
        if (error != "") {
            out.push_back("ERR " + error);
        }
        return out;
    }
    if (command == "ACT") {
        std::string error = act_tick(state, args, stack);
        if (error != "") {
            out.push_back("ERR " + error);
        }
        return out;
    }
    if (command == "UNDO") {
        std::string error = undo_match(state, stack);
        if (error != "") {
            out.push_back("ERR " + error);
        }
        return out;
    }
    if (command == "STATE") {
        if (args.size() != 0) {
            out.push_back("ERR ARGS");
            return out;
        }
        if (!state.ready) {
            out.push_back("ERR NOINIT");
            return out;
        }
        out.push_back(state_line(state));
        return out;
    }
    if (command == "QUERY") {
        return query_command(state, args);
    }
    if (command == "RANK") {
        return rank_command(state, args);
    }
    if (command == "STATS") {
        return stats_command(state, args);
    }
    out.push_back("ERR UNKNOWN");
    return out;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    MatchState state = new_state();
    std::vector<MatchState> stack;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = split_line(line);
        if (tokens.size() > 0 && upper(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> out = handle_line(state, stack, line);
        for (int index = 0; index < (int)out.size(); index += 1) {
            std::cout << out[index] << "\n";
        }
    }
    return 0;
}
