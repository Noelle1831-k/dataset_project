#include "app.hpp"

namespace app {

std::string do_init(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return ERR_ARGS;
    }
    long long cash = 0;
    long long capacity = 0;
    if (!int_arg(tokens, 1, cash) || !int_arg(tokens, 2, capacity)) {
        return ERR_ARGS;
    }
    if (cash < 0 || capacity < 0) {
        return ERR_RANGE;
    }
    state.ready = true;
    state.cash = cash;
    state.capacity = capacity;
    state.tick = 0;
    state.holding = 0;
    state.cogs = 0;
    state.skus.clear();
    state.history.clear();
    return "OK INIT " + std::to_string(cash) + " " + std::to_string(capacity);
}

std::string dispatch(State &state, const std::vector<std::string> &tokens) {
    const std::string &verb = tokens[0];
    if (verb == "INIT") {
        return do_init(state, tokens);
    }
    if (verb == "BUY") {
        return cmd_buy(state, tokens);
    }
    if (verb == "SELL") {
        return cmd_sell(state, tokens);
    }
    if (verb == "QUERY") {
        return cmd_query(state, tokens);
    }
    if (verb == "RANK") {
        return cmd_rank(state, tokens);
    }
    if (verb == "STATS") {
        return cmd_stats(state, tokens);
    }
    if (verb == "UNDO") {
        return cmd_undo(state, tokens);
    }
    return ERR_CMD;
}

int run(std::istream &input) {
    State state;
    std::string line;
    while (std::getline(input, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::cout << dispatch(state, tokens) << std::endl;
    }
    return 0;
}

}  // namespace app

int main() {
    return app::run(std::cin);
}
