#include "app.hpp"
#include <cctype>

static const int DEFAULT_CAP = 4;

static void handle_init(Store &store, std::vector<HistoryRec> &history,
                        const std::vector<std::string> &args) {
    if (args.size() > 1) {
        std::printf("ERR SYNTAX\n");
        return;
    }
    int cap = DEFAULT_CAP;
    if (args.size() == 1) {
        int value = 0;
        if (!parse_int_arg(args[0], &value)) {
            std::printf("ERR ARG\n");
            return;
        }
        if (value < 1 || value > 12) {
            std::printf("ERR RANGE\n");
            return;
        }
        cap = value;
    }
    store.reset(cap);
    history.clear();
    std::printf("OK INIT cap=%d\n", cap);
}

static bool dispatch(Store &store, std::vector<HistoryRec> &history, const std::string &line) {
    std::vector<std::string> tokens = split_ws(line);
    if (tokens.empty()) {
        return false;
    }
    std::string command = tokens[0];
    for (std::size_t index = 0; index < command.size(); index += 1) {
        command[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(command[index])));
    }
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT") {
        return true;
    }
    if (command == "INIT") {
        handle_init(store, history, args);
        return false;
    }
    if (command == "ADDCLASS") {
        mutation_add(store, args);
        return false;
    }
    if (command == "UPDATE") {
        mutation_update(store, history, args);
        return false;
    }
    if (command == "PICK") {
        mutation_pick(store, history, args);
        return false;
    }
    if (command == "DROP") {
        mutation_drop(store, history, args);
        return false;
    }
    if (command == "UNDO") {
        if (args.size() != 0) {
            std::printf("ERR SYNTAX\n");
        } else {
            history_undo(store, history);
        }
        return false;
    }
    if (command == "EVAL") {
        if (args.size() != 0) {
            std::printf("ERR SYNTAX\n");
        } else {
            analytics_eval(store);
        }
        return false;
    }
    if (command == "QUERY") {
        if (args.size() != 1) {
            std::printf("ERR SYNTAX\n");
            return false;
        }
        std::string role = canonical_role(args[0]);
        if (role.empty()) {
            std::printf("ERR ROLE\n");
        } else {
            query_role(store, role);
        }
        return false;
    }
    if (command == "RANK") {
        if (args.size() != 1) {
            std::printf("ERR SYNTAX\n");
            return false;
        }
        int k = 0;
        if (!parse_int_arg(args[0], &k)) {
            std::printf("ERR ARG\n");
            return false;
        }
        if (k < 1) {
            std::printf("ERR RANGE\n");
            return false;
        }
        ranking_top(store, k);
        return false;
    }
    if (command == "STATS") {
        if (args.size() != 0) {
            std::printf("ERR SYNTAX\n");
        } else {
            analytics_stats(store);
        }
        return false;
    }
    std::printf("ERR UNKNOWN\n");
    return false;
}

void run_stream(Store &store, std::vector<HistoryRec> &history, std::istream &source) {
    std::string line;
    while (std::getline(source, line)) {
        if (dispatch(store, history, line)) {
            break;
        }
    }
}

int main() {
    Store store;
    std::vector<HistoryRec> history;
    run_stream(store, history, std::cin);
    return 0;
}
