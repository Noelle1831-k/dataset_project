#include "app.hpp"

static std::string upper_copy(const std::string &text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); i += 1) {
        char ch = out[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return out;
}

std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                  Store &st, History &hist) {
    std::string name = upper_copy(tokens[0]);
    if (name == "ADD") {
        return cmd_add(tokens, st, hist);
    }
    if (name == "UPDATE") {
        return cmd_update(tokens, st, hist);
    }
    if (name == "REMOVE") {
        return cmd_remove(tokens, st, hist);
    }
    if (name == "QUARANTINE") {
        return cmd_quarantine(tokens, st, hist);
    }
    if (name == "SCAN") {
        return cmd_scan(tokens, st);
    }
    if (name == "LIST") {
        return cmd_list(tokens, st);
    }
    if (name == "TOP") {
        return cmd_top(tokens, st);
    }
    if (name == "STATS") {
        return cmd_stats(tokens, st);
    }
    if (name == "UNDO") {
        return apply_undo(st, hist);
    }
    return error_line("UNKNOWN_CMD");
}

std::vector<std::string> run_stream(std::istream &input) {
    Store st;
    History hist;
    std::vector<std::string> output;
    std::string line;
    while (std::getline(input, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_copy(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> rows = dispatch(tokens, st, hist);
        for (const std::string &row : rows) {
            output.push_back(row);
        }
    }
    return output;
}

int main() {
    std::vector<std::string> lines = run_stream(std::cin);
    for (const std::string &row : lines) {
        std::cout << row << "\n";
    }
    return 0;
}
