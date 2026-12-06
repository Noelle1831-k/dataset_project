#include "app.hpp"

#include <iostream>

namespace app {

static std::vector<std::string> wrap(const std::string &line) {
    std::vector<std::string> lines;
    lines.push_back(line);
    return lines;
}

static std::vector<std::string> dispatch(Store &store, History &hist,
                                         const std::vector<std::string> &tokens) {
    std::string name = to_upper(tokens[0]);
    std::vector<std::string> args;
    for (std::size_t index = 1; index < tokens.size(); ++index) {
        args.push_back(tokens[index]);
    }
    if (name == "ADD") {
        return wrap(cmd_add(store, hist, args));
    }
    if (name == "SET") {
        return wrap(cmd_set(store, hist, args));
    }
    if (name == "RUN") {
        return wrap(cmd_run(store, hist, args));
    }
    if (name == "DEL") {
        return wrap(cmd_del(store, hist, args));
    }
    if (name == "UNDO") {
        if (!args.empty()) {
            throw AppError("SYNTAX");
        }
        return wrap(undo(store, hist));
    }
    if (name == "LIST") {
        return cmd_list(store, args);
    }
    if (name == "RANK") {
        return cmd_rank(store, args);
    }
    if (name == "STATS") {
        return cmd_stats(store, args);
    }
    throw AppError("SYNTAX");
}

static int run_stream(std::istream &input) {
    Store store;
    History hist;
    std::string line;
    while (std::getline(input, line)) {
        std::vector<std::string> tokens = tokenize_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (to_upper(tokens[0]) == "QUIT") {
            return 0;
        }
        try {
            std::vector<std::string> lines = dispatch(store, hist, tokens);
            for (std::size_t index = 0; index < lines.size(); ++index) {
                std::cout << lines[index] << "\n";
            }
        } catch (const AppError &err) {
            std::cout << "ERR " << err.code << "\n";
        }
    }
    return 0;
}

}  // namespace app

int main(void) {
    std::ios::sync_with_stdio(false);
    return app::run_stream(std::cin);
}
