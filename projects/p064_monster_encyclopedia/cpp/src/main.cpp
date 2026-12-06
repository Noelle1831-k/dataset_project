#include "app.hpp"

static std::vector<std::string> split_lines(const std::string &text) {
    std::vector<std::string> lines;
    size_t start = 0;
    while (true) {
        size_t pos = text.find('\n', start);
        if (pos == std::string::npos) {
            lines.push_back(text.substr(start));
            break;
        }
        lines.push_back(text.substr(start, pos - start));
        start = pos + 1;
    }
    return lines;
}

DispatchResult dispatch_line(Store &state, const std::vector<std::string> &tokens) {
    DispatchResult out;
    out.alive = true;
    if (tokens.empty()) {
        return out;
    }
    std::string cmd = to_upper(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "QUIT") {
        if (!args.empty()) {
            out.lines.push_back("ERR ARG");
            return out;
        }
        out.alive = false;
        return out;
    }
    MutationResult result;
    bool known = true;
    if (cmd == "ADD") {
        result = add_monster(state, args);
    } else if (cmd == "UPDATE") {
        result = update_monster(state, args);
    } else if (cmd == "DEFEAT") {
        result = defeat_monster(state, args);
    } else if (cmd == "QUERY") {
        result = query_detail(state, args);
    } else if (cmd == "SEARCH") {
        result = query_search(state, args);
    } else if (cmd == "STATS") {
        result = analytics_stats(state, args);
    } else if (cmd == "UNDO") {
        if (!args.empty()) {
            result = make_err("ARG");
        } else {
            result = history_undo(state);
        }
    } else {
        known = false;
    }
    if (!known) {
        out.lines.push_back("ERR CMD");
        return out;
    }
    if (!result.ok) {
        out.lines.push_back("ERR " + result.text);
        return out;
    }
    history_record(state, result);
    out.lines = split_lines(result.text);
    return out;
}

int run_engine(std::istream &input) {
    Store state = new_store();
    history_init(state);
    std::string line;
    while (std::getline(input, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        DispatchResult out = dispatch_line(state, tokens);
        for (size_t index = 0; index < out.lines.size(); index += 1) {
            std::cout << out.lines[index] << "\n";
        }
        if (out.alive == false) {
            break;
        }
    }
    return 0;
}

int main(void) {
    return run_engine(std::cin);
}
