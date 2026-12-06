#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

void emit_error(const std::string& code) {
    std::cout << "ERR " << code << "\n";
}

void handle_add(Store& store, History& history, const std::vector<std::string>& tokens) {
    if (tokens.size() != 6) {
        emit_error("BAD_ARG");
        return;
    }
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    ShotInput values;
    if (!parser_parse_shot(args, values)) {
        emit_error("BAD_ARG");
        return;
    }
    std::string error = mutation_add(store, history, values);
    if (!error.empty()) {
        emit_error(error);
        return;
    }
    std::cout << "OK ADD " << values.id << "\n";
}

void handle_update(Store& store, History& history, const std::vector<std::string>& tokens) {
    if (tokens.size() != 6) {
        emit_error("BAD_ARG");
        return;
    }
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    ShotInput values;
    if (!parser_parse_shot(args, values)) {
        emit_error("BAD_ARG");
        return;
    }
    std::string error = mutation_update(store, history, values);
    if (!error.empty()) {
        emit_error(error);
        return;
    }
    std::cout << "OK UPDATE " << values.id << "\n";
}

void handle_delete(Store& store, History& history, const std::vector<std::string>& tokens) {
    if (tokens.size() != 2 || !parser_valid_name(tokens[1])) {
        emit_error("BAD_ARG");
        return;
    }
    std::string error = mutation_delete(store, history, tokens[1]);
    if (!error.empty()) {
        emit_error(error);
        return;
    }
    std::cout << "OK DEL " << tokens[1] << "\n";
}

void handle_undo(Store& store, History& history, const std::vector<std::string>& tokens) {
    if (tokens.size() != 1) {
        emit_error("BAD_ARG");
        return;
    }
    HistoryEntry entry;
    if (!history_undo(store, history, entry)) {
        emit_error("NO_HISTORY");
        return;
    }
    std::cout << "UNDO " << entry.kind << " " << entry.id << "\n";
}

void handle_list(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() != 3) {
        emit_error("BAD_ARG");
        return;
    }
    const std::string& player = tokens[1];
    int status = parser_parse_status(tokens[2]);
    if ((player != "*" && !parser_valid_name(player)) || status < 0) {
        emit_error("BAD_ARG");
        return;
    }
    query_list(store, player, status);
}

void handle_rank(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() != 3) {
        emit_error("BAD_ARG");
        return;
    }
    int metric = parser_parse_metric(tokens[1]);
    int top_n = 0;
    if (metric < 0 || !parser_parse_uint(tokens[2], 1, 50, top_n)) {
        emit_error("BAD_ARG");
        return;
    }
    ranking_print(store, metric, top_n);
}

void handle_stats(Store& store, const std::vector<std::string>& tokens) {
    if (tokens.size() > 2) {
        emit_error("BAD_ARG");
        return;
    }
    std::string scope = tokens.size() == 1 ? "*" : tokens[1];
    if (scope != "*" && !parser_valid_name(scope)) {
        emit_error("BAD_ARG");
        return;
    }
    ShotStats stats;
    if (!analytics_scope_stats(store, scope, stats)) {
        emit_error("NOT_FOUND");
        return;
    }
    analytics_print(scope, stats);
}

void dispatch(Store& store, History& history, const std::vector<std::string>& tokens) {
    const std::string& command = tokens[0];
    if (command == "ADD") {
        handle_add(store, history, tokens);
    } else if (command == "UPDATE") {
        handle_update(store, history, tokens);
    } else if (command == "DEL") {
        handle_delete(store, history, tokens);
    } else if (command == "UNDO") {
        handle_undo(store, history, tokens);
    } else if (command == "LIST") {
        handle_list(store, tokens);
    } else if (command == "RANK") {
        handle_rank(store, tokens);
    } else if (command == "STATS") {
        handle_stats(store, tokens);
    } else {
        emit_error("BAD_CMD");
    }
}

int main() {
    Store store;
    History history;
    store_init(store);
    history_init(history);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser_tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                return 0;
            }
            emit_error("BAD_ARG");
            continue;
        }
        dispatch(store, history, tokens);
    }
    return 0;
}
