#include "app.hpp"

static bool is_mutating(const std::string &cmd) {
    if (cmd == "PALETTE" || cmd == "ADD" || cmd == "DEL") {
        return true;
    }
    if (cmd == "MOVE" || cmd == "DUP") {
        return true;
    }
    return false;
}

static std::string upper_copy(const std::string &text) {
    std::string out;
    for (size_t i = 0; i < text.size(); i += 1) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            c = static_cast<char>(c - 'a' + 'A');
        }
        out.push_back(c);
    }
    return out;
}

static void emit(std::vector<std::string> &out, const std::vector<std::string> &rows) {
    for (size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i]);
    }
}

int main(void) {
    Store store;
    History history;
    std::vector<std::string> out;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> toks = tokenize(raw);
        if (toks.empty()) {
            continue;
        }
        std::string cmd = upper_copy(toks[0]);
        if (cmd == "QUIT") {
            break;
        }
        if (is_mutating(cmd)) {
            Store snap = store.clone();
            std::string result;
            bool ok = mut_dispatch(store, cmd, toks, result);
            if (ok) {
                history.commit(snap);
            }
            out.push_back(result);
            continue;
        }
        if (cmd == "UNDO") {
            std::string result;
            hist_handle(store, history, toks, result);
            out.push_back(result);
            continue;
        }
        if (cmd == "SHOW") {
            emit(out, query_handle(store, toks));
            continue;
        }
        if (cmd == "RANK") {
            emit(out, rank_handle(store, toks));
            continue;
        }
        if (cmd == "STATS") {
            emit(out, stats_handle(store, toks));
            continue;
        }
        out.push_back("ERR CMD");
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        std::cout << out[i] << "\n";
    }
    return 0;
}
