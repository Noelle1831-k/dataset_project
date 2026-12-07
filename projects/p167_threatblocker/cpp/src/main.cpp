#include "app.hpp"

#include <iostream>

namespace {

std::string trim_copy(const std::string &text) {
    std::size_t begin = text.find_first_not_of(" \t\r\n\v\f");
    if (begin == std::string::npos) {
        return "";
    }
    std::size_t end = text.find_last_not_of(" \t\r\n\v\f");
    return text.substr(begin, end - begin + 1);
}

std::string upper_copy(const std::string &text) {
    std::string out = text;
    for (std::size_t index = 0; index < out.size(); index += 1) {
        out[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(out[index])));
    }
    return out;
}

}

std::string dispatch(Store &store, const std::string &line) {
    std::vector<std::string> tokens = split_tokens(line);
    if (tokens.empty()) {
        return "";
    }
    std::string head = upper_copy(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (head == "ADDRULE") {
        return add_rule(store, args);
    }
    if (head == "UPD") {
        return update_rule(store, args);
    }
    if (head == "DEL") {
        return delete_rule(store, args);
    }
    if (head == "TOG") {
        return toggle_rule(store, args);
    }
    if (head == "SCAN") {
        std::string body = trim_copy(line);
        return scan_payload(store, trim_copy(body.substr(tokens[0].size())));
    }
    if (head == "LIST") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return list_rules(store);
    }
    if (head == "TOP") {
        if (args.size() != 1) {
            return "ERR ARGS";
        }
        int k = 0;
        if (!parse_positive(args[0], k)) {
            return "ERR BAD_K";
        }
        return top_rules(store, k);
    }
    if (head == "STATS") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return stats_report(store);
    }
    if (head == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return history_undo(store);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    Store store;
    store_init(store);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string stripped = trim_copy(line);
        if (stripped.empty()) {
            continue;
        }
        if (upper_copy(stripped) == "QUIT") {
            break;
        }
        std::string answer = dispatch(store, line);
        if (!answer.empty()) {
            std::cout << answer << "\n";
        }
    }
    return 0;
}
