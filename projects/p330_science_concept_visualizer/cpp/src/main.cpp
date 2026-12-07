#include "app.hpp"

static std::string upper_verb(const std::string &token) {
    std::string upper;
    for (size_t index = 0; index < token.size(); index += 1) {
        upper.push_back(static_cast<char>(
            std::toupper(static_cast<unsigned char>(token[index]))));
    }
    return upper;
}

std::string dispatch(Store &store, History &hist,
                     const std::vector<std::string> &tokens) {
    std::string verb = upper_verb(tokens[0]);
    std::vector<std::string> args;
    for (size_t index = 1; index < tokens.size(); index += 1) {
        args.push_back(tokens[index]);
    }
    if (verb == "ADD") {
        return add_scene(store, hist, args);
    }
    if (verb == "UPD") {
        return update_scene(store, hist, args);
    }
    if (verb == "DEL") {
        return delete_scene(store, hist, args);
    }
    if (verb == "UNDO") {
        return undo_command(store, hist, args);
    }
    if (verb == "LINK") {
        return link_scenes(store, hist, args);
    }
    if (verb == "QUERY") {
        return query_scenes(store, args);
    }
    if (verb == "RANK") {
        return rank_scenes(store, args);
    }
    if (verb == "STATS") {
        return stats_scenes(store, args);
    }
    return "ERR BAD_CMD";
}

int main(void) {
    Store store;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string verb = upper_verb(tokens[0]);
        if (verb == "QUIT" || verb == "EOF") {
            break;
        }
        std::string result = dispatch(store, hist, tokens);
        std::cout << result << "\n";
    }
    return 0;
}
