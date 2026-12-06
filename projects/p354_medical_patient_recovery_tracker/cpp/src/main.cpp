#include "app.hpp"

static std::string trim(const std::string &line) {
    size_t begin = 0;
    while (begin < line.size()) {
        char ch = line[begin];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        begin++;
    }
    size_t end = line.size();
    while (end > begin) {
        char ch = line[end - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        end--;
    }
    return line.substr(begin, end - begin);
}

std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &tokens) {
    std::vector<std::string> args;
    for (size_t i = 1; i < tokens.size(); i++) {
        args.push_back(tokens[i]);
    }
    Entry entry;
    entry.has_record = false;
    if (tokens[0] == "ADD") {
        std::string status = cmd_add(store, args, entry);
        if (status != "OK") {
            return status;
        }
        history_push(history, entry);
        return "OK";
    }
    if (tokens[0] == "MILESTONE") {
        std::string status = cmd_milestone(store, args, entry);
        if (status != "OK") {
            return status;
        }
        history_push(history, entry);
        return "OK";
    }
    if (tokens[0] == "UPDATE") {
        std::string status = cmd_update(store, args, entry);
        if (status != "OK") {
            return status;
        }
        history_push(history, entry);
        return "OK";
    }
    if (tokens[0] == "DEL") {
        std::string status = cmd_delete(store, args, entry);
        if (status != "OK") {
            return status;
        }
        history_push(history, entry);
        return "OK";
    }
    if (tokens[0] == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        std::string code = history_undo(history, store);
        if (!code.empty()) {
            return code;
        }
        return "OK";
    }
    if (tokens[0] == "QUERY") {
        return run_query(store, args);
    }
    if (tokens[0] == "RANK") {
        return run_rank(store, args);
    }
    if (tokens[0] == "STATS") {
        return run_stats(store, args);
    }
    return "ERR CMD";
}

int main(void) {
    Store store;
    History history;
    history.dropped = 0;
    std::ios::sync_with_stdio(false);
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trim(raw);
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" || tokens[0] == "EOF") {
            break;
        }
        std::string out = dispatch(store, history, tokens);
        if (out.empty()) {
            continue;
        }
        std::cout << out << "\n";
    }
    return 0;
}
