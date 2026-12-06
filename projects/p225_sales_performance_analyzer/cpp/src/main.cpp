#include "app.hpp"

void dispatch(Store &store, History &history, const std::vector<std::string> &tokens,
              std::vector<std::string> &out) {
    const std::string &cmd = tokens[0];
    if (cmd == "ADD") {
        apply_add(store, history, tokens, out);
        return;
    }
    if (cmd == "UPDATE") {
        apply_update(store, history, tokens, out);
        return;
    }
    if (cmd == "DEL") {
        apply_delete(store, history, tokens, out);
        return;
    }
    if (cmd == "UNDO") {
        if (tokens.size() != 1) {
            fail("SYNTAX");
        }
        apply_undo(store, history, out);
        return;
    }
    if (cmd == "GET") {
        query_get(store, tokens, out);
        return;
    }
    if (cmd == "LIST") {
        query_list(store, tokens, out);
        return;
    }
    if (cmd == "RANK") {
        apply_rank(store, tokens, out);
        return;
    }
    if (cmd == "STATS") {
        apply_stats(store, tokens, out);
        return;
    }
    fail("SYNTAX");
}

int run(std::istream &stream) {
    Store store;
    History history;
    store_init(store);
    history_init(history);
    std::string line;
    while (std::getline(stream, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out;
        try {
            dispatch(store, history, tokens, out);
        } catch (const AppError &err) {
            std::cout << "ERR " << err.code << "\n";
            continue;
        }
        for (std::size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}

int main() {
    int code = run(std::cin);
    return code;
}
