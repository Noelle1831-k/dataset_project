#include "app.hpp"

static std::string upper_copy(const std::string &text) {
    std::string result = text;
    for (std::size_t i = 0; i < result.size(); ++i) {
        result[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

std::vector<std::string> handle(Game &game, const std::vector<std::string> &tokens) {
    std::string cmd = upper_copy(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "INIT") {
        return init_command(game, args);
    }
    if (cmd == "CLAIM") {
        return claim_command(game, args);
    }
    if (cmd == "MOVE") {
        return move_command(game, args);
    }
    if (cmd == "TICK") {
        return tick_command(game, args);
    }
    if (cmd == "UNDO") {
        return undo_command(game, args);
    }
    if (cmd == "QUERY") {
        return query_command(game, args);
    }
    if (cmd == "RANK") {
        return rank_command(game, args);
    }
    if (cmd == "STATS") {
        return stats_command(game, args);
    }
    return {"ERR SYNTAX"};
}

void run() {
    Game game;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        if (!tokenize(line, tokens)) {
            continue;
        }
        if (upper_copy(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> output = handle(game, tokens);
        for (std::size_t i = 0; i < output.size(); ++i) {
            std::cout << output[i] << "\n";
        }
    }
}

int main(void) {
    run();
    return 0;
}
