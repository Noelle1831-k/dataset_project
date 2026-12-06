#include "app.hpp"

std::string dispatch(Board &board, History &history,
                     const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "INIT") {
        if (args.size() != 1) {
            return "ERR ARG";
        }
        ll gold = 0;
        if (!bounded_int(args[0], 0, 1000000000, gold)) {
            return "ERR ARG";
        }
        board.reset(gold);
        history.clear();
        return "OK INIT " + std::to_string(gold);
    }
    if (command == "ADD") {
        return add_listing(board, history, args);
    }
    if (command == "UPDATE") {
        return update_listing(board, history, args);
    }
    if (command == "DEL") {
        return delete_listing(board, history, args);
    }
    if (command == "BUY") {
        return buy_listing(board, history, args);
    }
    if (command == "RATE") {
        return rate_player(board, history, args);
    }
    if (command == "SEARCH") {
        return search_listings(board, args);
    }
    if (command == "RANK") {
        return rank_sellers(board, args);
    }
    if (command == "STATS") {
        return stats_report(board, args);
    }
    if (command == "UNDO") {
        return history.undo(board, args);
    }
    return "ERR COMMAND";
}

int main() {
    Board board;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::cout << dispatch(board, history, tokens) << "\n";
    }
    return 0;
}
