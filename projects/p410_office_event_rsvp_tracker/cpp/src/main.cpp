#include "app.hpp"

#include <iostream>

static bool is_blank(const std::string &line) {
    for (size_t i = 0; i < line.size(); i += 1) {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r') {
            return false;
        }
    }
    return true;
}

static std::vector<std::string> dispatch(State *state, const std::string &line) {
    std::string parts[32];
    int count = split_tokens(line, parts, 32);
    if (count == 0) {
        return std::vector<std::string>();
    }
    const std::string &command = parts[0];
    if (command == "EVENT") {
        return std::vector<std::string>{handle_event(state, parts, count)};
    }
    if (command == "INVITE") {
        return std::vector<std::string>{handle_invite(state, parts, count)};
    }
    if (command == "RSVP") {
        return std::vector<std::string>{handle_rsvp(state, parts, count)};
    }
    if (command == "UNDO") {
        return std::vector<std::string>{handle_undo(state, parts, count)};
    }
    if (command == "LIST") {
        return handle_list(state, parts, count);
    }
    if (command == "RANK") {
        return handle_rank(state, parts, count);
    }
    if (command == "STATS") {
        return handle_stats(state, parts, count);
    }
    if (command == "CAL") {
        return handle_cal(state, parts, count);
    }
    return std::vector<std::string>{"ERR UNKNOWN_CMD"};
}

static void run(std::istream &input) {
    State state;
    state_init(&state);
    std::string line;
    while (std::getline(input, line)) {
        if (is_blank(line)) {
            continue;
        }
        std::string parts[32];
        int count = split_tokens(line, parts, 32);
        if (count == 0) {
            continue;
        }
        if (parts[0] == "QUIT") {
            break;
        }
        std::vector<std::string> rows = dispatch(&state, line);
        for (size_t i = 0; i < rows.size(); i += 1) {
            std::cout << rows[i] << '\n';
        }
    }
}

int main() {
    run(std::cin);
    return 0;
}
