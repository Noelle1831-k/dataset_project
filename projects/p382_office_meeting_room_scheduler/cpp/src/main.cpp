#include "app.hpp"

#include <iostream>
#include <utility>

namespace {

void emit_error(const std::string &code) {
    std::cout << "ERR " << code << "\n";
}

void finish_mutation(History &undo_stack, const MutationResult &result) {
    if (!result.error.empty()) {
        undo_stack.discard();
        emit_error(result.error);
        return;
    }
    std::cout << result.line << "\n";
}

bool handle_query(Store &store, const std::vector<std::string> &tokens) {
    std::vector<long long> args;
    if (!parse_uint_args(tokens, 3, args)) {
        emit_error(tokens.size() != 4 ? "SYNTAX" : "ARG");
        return true;
    }
    if (store.room(args[0]) == nullptr) {
        emit_error("ROOM_NOT_FOUND");
        return true;
    }
    std::string time_error = validate_interval(args[1], args[2]);
    if (!time_error.empty()) {
        emit_error(time_error);
        return true;
    }
    std::vector<Booking> selected = query_bookings(store, args[0], args[1], args[2]);
    for (const std::string &line : format_query(selected)) {
        std::cout << line << "\n";
    }
    return true;
}

bool dispatch(Store &store, History &undo_stack,
              const std::vector<std::string> &tokens) {
    std::string command = command_of(tokens);
    if (command.empty()) {
        return true;
    }
    if (command == "QUIT") {
        return false;
    }
    if (command == "ROOM") {
        std::vector<long long> args;
        if (!parse_uint_args(tokens, 3, args)) {
            emit_error(tokens.size() != 4 ? "SYNTAX" : "ARG");
            return true;
        }
        undo_stack.record(store, "ROOM");
        finish_mutation(undo_stack, room_command(store, args[0], args[1], args[2]));
        return true;
    }
    if (command == "BOOK") {
        std::vector<long long> args;
        if (!parse_uint_args(tokens, 5, args)) {
            emit_error(tokens.size() != 6 ? "SYNTAX" : "ARG");
            return true;
        }
        undo_stack.record(store, "BOOK");
        finish_mutation(undo_stack,
                        book_command(store, args[0], args[1], args[2], args[3],
                                     args[4]));
        return true;
    }
    if (command == "CANCEL") {
        std::vector<long long> args;
        if (!parse_uint_args(tokens, 1, args)) {
            emit_error(tokens.size() != 2 ? "SYNTAX" : "ARG");
            return true;
        }
        undo_stack.record(store, "CANCEL");
        finish_mutation(undo_stack, cancel_command(store, args[0]));
        return true;
    }
    if (command == "MOVE") {
        std::vector<long long> args;
        if (!parse_uint_args(tokens, 4, args)) {
            emit_error(tokens.size() != 5 ? "SYNTAX" : "ARG");
            return true;
        }
        undo_stack.record(store, "MOVE");
        finish_mutation(undo_stack,
                        move_command(store, args[0], args[1], args[2], args[3]));
        return true;
    }
    if (command == "QUERY") {
        return handle_query(store, tokens);
    }
    if (command == "RANK") {
        std::vector<long long> args;
        if (!parse_uint_args(tokens, 1, args)) {
            emit_error(tokens.size() != 2 ? "SYNTAX" : "ARG");
            return true;
        }
        if (args[0] <= 0) {
            emit_error("RANGE");
            return true;
        }
        for (const std::string &line : format_rank(ranked_rooms(store, args[0]))) {
            std::cout << line << "\n";
        }
        return true;
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            emit_error("SYNTAX");
            return true;
        }
        std::cout << format_stats(collect_stats(store)) << "\n";
        return true;
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            emit_error("SYNTAX");
            return true;
        }
        std::string action = undo_stack.undo(store);
        if (action.empty()) {
            emit_error("NO_UNDO");
        } else {
            std::cout << "OK UNDO " << action << "\n";
        }
        return true;
    }
    emit_error("UNKNOWN");
    return true;
}

}  // namespace

int main(void) {
    Store store;
    History undo_stack(1000);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (!dispatch(store, undo_stack, tokens)) {
            break;
        }
    }
    return 0;
}
