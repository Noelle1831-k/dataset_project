#include "../src/app.hpp"
#include <iostream>

namespace app {

static void requireLength(const std::vector<std::string> &tokens, std::size_t expected) {
    if (tokens.size() != expected) {
        throw AppError{"SYNTAX"};
    }
}

static std::string dispatch(State &state, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "INIT") {
        requireLength(tokens, 3);
        int width = parseIntToken(tokens[1]);
        int height = parseIntToken(tokens[2]);
        if (width < 1 || width > MAX_DIM) {
            throw AppError{"RANGE"};
        }
        if (height < 1 || height > MAX_DIM) {
            throw AppError{"RANGE"};
        }
        initState(state, width, height);
        return "OK INIT " + std::to_string(width) + " " + std::to_string(height);
    }
    if (command == "TILE") {
        if (tokens.size() < 2) {
            throw AppError{"SYNTAX"};
        }
        const std::string &action = tokens[1];
        if (action == "ADD") {
            requireLength(tokens, 7);
            if (!validId(tokens[2])) {
                throw AppError{"ID"};
            }
            int kind = parseKind(tokens[3]);
            int x = parseIntToken(tokens[4]);
            int y = parseIntToken(tokens[5]);
            int value = parseIntToken(tokens[6]);
            addTile(state, tokens[2], kind, x, y, value);
            return "OK ADD " + tokens[2];
        }
        if (action == "EDIT") {
            requireLength(tokens, 6);
            if (!validId(tokens[2])) {
                throw AppError{"ID"};
            }
            int x = parseIntToken(tokens[3]);
            int y = parseIntToken(tokens[4]);
            int value = parseIntToken(tokens[5]);
            editTile(state, tokens[2], x, y, value);
            return "OK EDIT " + tokens[2];
        }
        if (action == "DEL") {
            requireLength(tokens, 3);
            if (!validId(tokens[2])) {
                throw AppError{"ID"};
            }
            deleteTile(state, tokens[2]);
            return "OK DEL " + tokens[2];
        }
        throw AppError{"SYNTAX"};
    }
    if (command == "LINK") {
        requireLength(tokens, 3);
        if (!validId(tokens[1]) || !validId(tokens[2])) {
            throw AppError{"ID"};
        }
        linkTiles(state, tokens[1], tokens[2]);
        return "OK LINK " + tokens[1] + " " + tokens[2];
    }
    if (command == "UNDO") {
        requireLength(tokens, 1);
        undo(state);
        return "OK UNDO";
    }
    if (command == "SCORE") {
        requireLength(tokens, 1);
        return scoreReport(state);
    }
    if (command == "TOP") {
        if (tokens.size() != 3 && tokens.size() != 4) {
            throw AppError{"SYNTAX"};
        }
        int k = parseIntToken(tokens[1]);
        int kind = 0;
        if (tokens.size() == 4) {
            kind = parseKind(tokens[3]);
        }
        return formatTop(state, k, kind);
    }
    if (command == "STATS") {
        requireLength(tokens, 1);
        return statsReport(state);
    }
    if (command == "QUIT") {
        requireLength(tokens, 1);
        return "__QUIT__";
    }
    throw AppError{"UNKNOWN"};
}

int run() {
    State state = newState();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        try {
            std::string output = dispatch(state, tokens);
            if (output == "__QUIT__") {
                break;
            }
            std::cout << output << "\n";
        } catch (const AppError &error) {
            std::cout << "ERR " << error.code << "\n";
        }
    }
    return 0;
}

}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);
    return app::run();
}
