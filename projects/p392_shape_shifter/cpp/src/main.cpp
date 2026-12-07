#include "app.hpp"

#include <cctype>
#include <iostream>

std::vector<std::string> execute(Game &game, const std::string &raw_line) {
    std::vector<std::string> tokens = tokenize(raw_line);
    if (tokens.empty()) {
        return std::vector<std::string>();
    }
    std::string command = tokens[0];
    for (std::size_t index = 0; index < command.size(); ++index) {
        command[index] = static_cast<char>(
            std::toupper(static_cast<unsigned char>(command[index])));
    }
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    try {
        if (command == "QUIT") {
            if (!args.empty()) {
                return std::vector<std::string>(1, "ERR SYNTAX");
            }
            return std::vector<std::string>(1, "QUIT");
        }
        if (command == "INIT") {
            InitArgs values = parse_init(args);
            game.reset(values.width, values.height, values.mask);
            return std::vector<std::string>(1,
                "OK INIT w=" + std::to_string(values.width) +
                " h=" + std::to_string(values.height) +
                " target=" + std::to_string(target_total(game)));
        }
        if (!game.initialized) {
            return std::vector<std::string>(1, "ERR STATE");
        }
        if (command == "ADD") {
            AddArgs values = parse_add(args);
            return std::vector<std::string>(1,
                add_piece(game, values.id, values.kind, values.size));
        }
        if (command == "PLACE") {
            PlaceArgs values = parse_place(args);
            return std::vector<std::string>(1,
                place_piece(game, values.id, values.x, values.y));
        }
        if (command == "ROTATE") {
            int id = parse_rotate(args);
            return std::vector<std::string>(1, rotate_piece(game, id));
        }
        if (command == "REMOVE") {
            int id = parse_remove(args);
            return std::vector<std::string>(1, remove_piece(game, id));
        }
        if (command == "UNDO") {
            int count = parse_undo(args);
            return std::vector<std::string>(1, undo_count(game, count));
        }
        if (command == "STATE") {
            parse_empty(args);
            return state_lines(game);
        }
        if (command == "STATS") {
            parse_empty(args);
            return stats_lines(game);
        }
        return std::vector<std::string>(1, "ERR UNKNOWN");
    } catch (const ParseError &error) {
        return std::vector<std::string>(1, error.code);
    } catch (const std::exception &) {
        return std::vector<std::string>(1, "ERR ARG");
    }
}

int main(void) {
    Game game;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> output = execute(game, line);
        for (std::size_t index = 0; index < output.size(); ++index) {
            if (output[index] == "QUIT") {
                return 0;
            }
            std::cout << output[index] << "\n";
        }
    }
    return 0;
}
