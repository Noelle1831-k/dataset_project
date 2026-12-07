#include "app.hpp"

static void dispatch(App &app, const std::vector<std::string> &tokens) {
    std::string command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        cmd_add(app, args);
    } else if (command == "EDIT") {
        cmd_edit(app, args);
    } else if (command == "REMOVE") {
        cmd_remove(app, args);
    } else if (command == "LINK") {
        cmd_link(app, args);
    } else if (command == "FLOW") {
        cmd_flow(app, args);
    } else if (command == "STATS") {
        cmd_stats(app, args);
    } else if (command == "UNDO") {
        if (!args.empty()) {
            emit_error("SYNTAX");
            return;
        }
        std::string action = undo_last(app);
        if (action.empty()) {
            emit_error("NO_UNDO");
        } else {
            std::cout << "UNDO " << action << "\n";
        }
    } else {
        emit_error("UNKNOWN");
    }
}

int main() {
    App app;
    store_init(app);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        dispatch(app, tokens);
    }
    return 0;
}
