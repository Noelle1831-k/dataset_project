#include "app.hpp"

static std::string trim(const std::string &text) {
    int left = 0;
    int right = static_cast<int>(text.size()) - 1;
    while (left <= right && std::isspace(static_cast<unsigned char>(text[left]))) {
        left += 1;
    }
    while (right >= left && std::isspace(static_cast<unsigned char>(text[right]))) {
        right -= 1;
    }
    return text.substr(left, right - left + 1);
}

static std::vector<std::string> tokenize(const std::string &line) {
    std::istringstream input(line);
    std::vector<std::string> tokens;
    std::string token;
    while (input >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

static bool dispatch(Store &store, const std::string &line, std::vector<std::string> &out) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return true;
    }
    std::string command = tokens[0];
    for (char &ch : command) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "INIT") {
        out.push_back(init_game(store, args));
    } else if (command == "ADD") {
        out.push_back(add_realm(store, args));
    } else if (command == "TRAIN") {
        out.push_back(train(store, args));
    } else if (command == "MOVE") {
        out.push_back(move_army(store, args));
    } else if (command == "UNDO") {
        out.push_back(undo(store, args));
    } else if (command == "LIST") {
        out = list_realms(store, args);
    } else if (command == "RANK") {
        out = rank(store, args);
    } else if (command == "STATS") {
        out = stats(store, args);
    } else if (command == "QUIT") {
        return false;
    } else {
        out.push_back("ERR CMD");
    }
    return true;
}

int main(void) {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> out;
        bool running = dispatch(store, line, out);
        for (int i = 0; i < static_cast<int>(out.size()); i += 1) {
            std::cout << out[i] << "\n";
        }
        if (!running) {
            break;
        }
    }
    return 0;
}
