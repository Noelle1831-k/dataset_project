#include "app.hpp"

#include <iostream>

static void runSearch(Store &state, const std::vector<std::string> &tokens,
                      std::vector<std::string> &out) {
    if (tokens.size() != 2) {
        out.push_back("ERR ARGS");
        return;
    }
    std::string term;
    if (!textField(tokens[1], 200, term)) {
        out.push_back("ERR FIELD");
        return;
    }
    std::vector<Match> matches = searchMatches(state, term);
    if (matches.empty()) {
        out.push_back("NONE");
        return;
    }
    sortSearch(matches);
    for (std::size_t i = 0; i < matches.size(); ++i) {
        const Book &book = matches[i].book;
        out.push_back("RESULT " + std::to_string(book.id) + " " +
                      std::to_string(matches[i].relevance) + " " +
                      std::to_string(book.score) + " " + book.title);
    }
}

static void runList(Store &state, const std::vector<std::string> &tokens,
                    std::vector<std::string> &out) {
    if (tokens.size() != 1 && tokens.size() != 3) {
        out.push_back("ERR ARGS");
        return;
    }
    int low = 0;
    int high = 2100;
    if (tokens.size() == 3) {
        if (!parseInteger(tokens[1], low) || !parseInteger(tokens[2], high)) {
            out.push_back("ERR INT");
            return;
        }
        if (low < 0 || high > 2100 || low > high) {
            out.push_back("ERR RANGE");
            return;
        }
    }
    std::vector<Book> selected = yearRange(state, low, high);
    if (selected.empty()) {
        out.push_back("NONE");
        return;
    }
    sortList(selected);
    for (std::size_t i = 0; i < selected.size(); ++i) {
        const Book &book = selected[i];
        out.push_back("LIST " + std::to_string(book.id) + " " +
                      std::to_string(book.year) + " " +
                      std::to_string(book.score) + " " + book.title);
    }
}

static void dispatch(Store &state, const std::vector<std::string> &tokens,
                     std::vector<std::string> &out) {
    const std::string &command = tokens[0];
    if (command == "ADD") {
        addBookCommand(state, tokens, out);
    } else if (command == "UPDATE") {
        updateBookCommand(state, tokens, out);
    } else if (command == "DEL") {
        deleteBookCommand(state, tokens, out);
    } else if (command == "SEARCH") {
        runSearch(state, tokens, out);
    } else if (command == "LIST") {
        runList(state, tokens, out);
    } else if (command == "READ") {
        readBookCommand(state, tokens, out);
    } else if (command == "DROP") {
        dropBookCommand(state, tokens, out);
    } else if (command == "UNDO") {
        undoCommand(state, tokens, out);
    } else if (command == "STATS") {
        if (tokens.size() != 1) {
            out.push_back("ERR ARGS");
        } else {
            out.push_back(formatStats(state));
        }
    } else {
        out.push_back("ERR CMD");
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    Store state;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string clean = trimText(line);
        if (clean.empty()) {
            continue;
        }
        std::vector<std::string> tokens;
        bool valid = tokenizeLine(clean, tokens);
        if (!valid || tokens.empty()) {
            std::cout << "ERR ARGS\n";
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out;
        dispatch(state, tokens, out);
        for (std::size_t i = 0; i < out.size(); ++i) {
            std::cout << out[i] << '\n';
        }
    }
    return 0;
}
