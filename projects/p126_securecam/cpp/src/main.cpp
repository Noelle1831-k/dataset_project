#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch(State &state, const std::vector<std::string> &tokens) {
    const std::string &name = tokens[0];
    if (name == "CAM_ADD") {
        return do_add(state, tokens);
    }
    if (name == "CAM_UPDATE") {
        return do_update(state, tokens);
    }
    if (name == "CAM_DEL") {
        return do_del(state, tokens);
    }
    if (name == "EVENT") {
        return do_event(state, tokens);
    }
    if (name == "QUERY") {
        return do_query(state, tokens);
    }
    if (name == "RANK") {
        return do_rank(state, tokens);
    }
    if (name == "STATS") {
        return do_stats(state, tokens);
    }
    if (name == "UNDO") {
        return do_undo(state, tokens);
    }
    std::vector<std::string> out;
    out.push_back("ERR UNKNOWN_CMD");
    return out;
}

int main(void) {
    State state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() != 1) {
                std::cout << "ERR ARG_COUNT\n";
                continue;
            }
            break;
        }
        std::vector<std::string> results = dispatch(state, tokens);
        for (size_t i = 0; i < results.size(); i += 1) {
            std::cout << results[i] << "\n";
        }
    }
    return 0;
}
