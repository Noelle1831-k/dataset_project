#include "app.hpp"

#include <iostream>

static std::string success_line(const std::vector<std::string> &tokens,
                                const std::string &code) {
    if (code != "OK") {
        return "ERR " + code;
    }
    if (tokens[0] == "SHELF") {
        return "OK SHELF " + tokens[1];
    }
    return "OK " + tokens[0] + " " + tokens[1];
}

bool handle_command(Store &store, History &history, const std::string &line,
                    std::vector<std::string> &output) {
    std::vector<std::string> tokens = split_words(line);
    if (tokens.empty()) {
        return true;
    }
    const std::string command = tokens[0];
    if (command == "QUIT") {
        return false;
    }
    if (command == "SHELF" || command == "ADD" || command == "UPDATE" ||
        command == "REMOVE") {
        std::string code;
        if (command == "SHELF") {
            code = create_shelf(store, history, tokens);
        } else if (command == "ADD") {
            code = add_book(store, history, tokens);
        } else if (command == "UPDATE") {
            code = update_book(store, history, tokens);
        } else {
            code = remove_book(store, history, tokens);
        }
        output.push_back(success_line(tokens, code));
        return true;
    }
    if (command == "SEARCH") {
        if (tokens.size() != 4) {
            output.push_back("ERR ARG");
            return true;
        }
        const std::string &scope = tokens[1];
        if (scope != "*" && !valid_name(scope)) {
            output.push_back("ERR ARG");
            return true;
        }
        if (scope != "*" && store.find_shelf(scope) == nullptr) {
            output.push_back("ERR SHELF");
            return true;
        }
        bool ok = false;
        int low = parse_uint(tokens[2], 0, 100, ok);
        if (!ok) {
            output.push_back("ERR RATING");
            return true;
        }
        int high = parse_uint(tokens[3], 0, 10000, ok);
        if (!ok) {
            output.push_back("ERR PAGES");
            return true;
        }
        output = render(collect(store, scope, low, high));
        return true;
    }
    if (command == "REPORT") {
        if (tokens.size() != 2) {
            output.push_back("ERR ARG");
            return true;
        }
        const std::string &scope = tokens[1];
        if (scope != "*" && !valid_name(scope)) {
            output.push_back("ERR ARG");
            return true;
        }
        if (scope != "*" && store.find_shelf(scope) == nullptr) {
            output.push_back("ERR SHELF");
            return true;
        }
        output.push_back(analytics_report(store, scope));
        return true;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            output.push_back("ERR ARG");
            return true;
        }
        output.push_back(history.undo(store) ? "OK UNDO" : "ERR HISTORY");
        return true;
    }
    output.push_back("ERR UNKNOWN");
    return true;
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> output;
        if (!handle_command(store, history, line, output)) {
            break;
        }
        for (const std::string &row : output) {
            std::cout << row << "\n";
        }
    }
    return 0;
}
