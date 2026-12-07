#include "app.hpp"

namespace {

bool is_exit_word(const std::string &command) {
    return command == "QUIT" || command == "EXIT";
}

} /* namespace */

std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                  Store *store, History *hist) {
    std::vector<std::string> out;
    const std::string &command = tokens[0];
    if (command == "ADD") {
        return cmd_add(store, hist, tokens);
    }
    if (command == "UPDATE") {
        return cmd_update(store, hist, tokens);
    }
    if (command == "DEL") {
        return cmd_delete(store, hist, tokens);
    }
    if (command == "COMPUTE") {
        return cmd_compute(store, tokens);
    }
    if (command == "TOP") {
        return cmd_top(store, tokens);
    }
    if (command == "QUERY") {
        return cmd_query(store, tokens);
    }
    if (command == "STATS") {
        return cmd_stats(store, tokens);
    }
    if (command == "UNDO") {
        if (!need_args(tokens, 1)) {
            out.push_back("ERR BAD_ARGS");
            return out;
        }
        out.push_back(undo_last(store, hist));
        return out;
    }
    out.push_back("ERR UNKNOWN");
    return out;
}

int main(void) {
    std::ios::sync_with_stdio(false);
    Store store;
    History hist;
    store_init(&store);
    history_init(&hist);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        if (!tokenize_line(line, tokens)) {
            continue;
        }
        if (is_exit_word(tokens[0])) {
            break;
        }
        std::vector<std::string> responses = dispatch(tokens, &store, &hist);
        for (std::size_t index = 0; index < responses.size(); index += 1) {
            std::cout << responses[index] << "\n";
        }
    }
    std::cout.flush();
    return 0;
}
