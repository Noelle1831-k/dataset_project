#include "app.hpp"

#include <iostream>

namespace {

std::string upper_text(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); i += 1) {
        out[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[i])));
    }
    return out;
}

void emit(const std::vector<std::string> &rows) {
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        std::printf("%s\n", rows[i].c_str());
    }
}

}

int main(void) {
    Store store;
    History history;
    std::string line;
    std::vector<std::string> tokens;
    while (std::getline(std::cin, line)) {
        parser::tok_split(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        std::string command = upper_text(tokens[0]);
        if (command == "QUIT" && tokens.size() == 1) {
            break;
        }
        std::vector<std::string> raw(tokens.begin() + 1, tokens.end());
        std::vector<std::string> rows;
        if (command == "ADD") {
            rows.push_back(mutations::add_task(store, history, raw));
        } else if (command == "UPD") {
            rows.push_back(mutations::update_task(store, history, raw));
        } else if (command == "DEL") {
            rows.push_back(mutations::delete_task(store, history, raw));
        } else if (command == "UNDO") {
            if (raw.size() != 0) {
                rows.push_back("ERR SYNTAX");
            } else if (!history.can_undo()) {
                rows.push_back("ERR EMPTY");
            } else {
                history.undo(store);
                rows.push_back("OK UNDO");
            }
        } else if (command == "PLAN") {
            rows = ranking::handle_plan(store, raw);
        } else if (command == "RANK") {
            rows = ranking::handle_rank(store, raw);
        } else if (command == "QUERY") {
            rows = query::handle_query(store, raw);
        } else if (command == "STATS") {
            rows = analytics::handle_stats(store, raw);
        } else if (command == "LIST") {
            rows = query::handle_list(store, raw);
        } else {
            rows.push_back("ERR SYNTAX");
        }
        emit(rows);
    }
    return 0;
}
