#include "app.hpp"
#include <iostream>

std::vector<std::string> dispatch(World &world,
                                  const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "INIT") {
        if (tokens.size() != 1) {
            return {"ERR ARGS"};
        }
        store::clear_world(world);
        history::clear_history();
        return {"INIT"};
    }
    CommandResult result;
    if (command == "ADD") {
        result = mutations::add_command(world, tokens);
    } else if (command == "BUILD") {
        result = mutations::build_command(world, tokens);
    } else if (command == "RAID") {
        result = mutations::raid_command(world, tokens);
    } else if (command == "UNDO") {
        result = history::undo_command(world, tokens);
    } else if (command == "QUERY") {
        return query::query_command(world, tokens).lines;
    } else if (command == "RANK") {
        return ranking::rank_command(world, tokens).lines;
    } else {
        return {"ERR CMD"};
    }
    if (result.ok) {
        return {result.data};
    }
    return {"ERR " + result.data};
}

int run_stream() {
    World world = store::new_world();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser::tokenize(line);
        if (tokens.size() == 0) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            std::cout << "ERR ARGS\n";
            continue;
        }
        std::vector<std::string> output = dispatch(world, tokens);
        for (size_t i = 0; i < output.size(); i += 1) {
            std::cout << output[i] << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run_stream();
}
