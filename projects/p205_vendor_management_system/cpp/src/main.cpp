#include "app.hpp"

std::string upper_command(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); ++index) {
        if (result[index] >= 'a' && result[index] <= 'z') {
            result[index] = static_cast<char>(result[index] - 32);
        }
    }
    return result;
}

std::vector<std::string> handle_add(Store &store, History &history,
                                    const std::vector<std::string> &tokens) {
    Vendor vendor;
    ErrorCode code = parse_add(tokens, vendor);
    if (code != ERR_NONE) {
        return std::vector<std::string>(1, error_text(code));
    }
    if (store_has(store, vendor.id)) {
        return std::vector<std::string>(1, "ERR DUP");
    }
    history_record(history, store);
    add_vendor(store, vendor);
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "OK ADD %d", vendor.id);
    return std::vector<std::string>(1, std::string(buffer));
}

std::vector<std::string> handle_update(Store &store, History &history,
                                       const std::vector<std::string> &tokens) {
    UpdateArgs args;
    ErrorCode code = parse_update(tokens, args);
    if (code != ERR_NONE) {
        return std::vector<std::string>(1, error_text(code));
    }
    if (!store_has(store, args.id)) {
        return std::vector<std::string>(1, "ERR NOTFOUND");
    }
    history_record(history, store);
    update_vendor(store, args);
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "OK UPD %d", args.id);
    return std::vector<std::string>(1, std::string(buffer));
}

std::vector<std::string> handle_delete(Store &store, History &history,
                                       const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return std::vector<std::string>(1, "ERR SYNTAX");
    }
    int id = 0;
    ErrorCode code = parse_id(tokens[1], id);
    if (code != ERR_NONE) {
        return std::vector<std::string>(1, error_text(code));
    }
    if (!store_has(store, id)) {
        return std::vector<std::string>(1, "ERR NOTFOUND");
    }
    history_record(history, store);
    delete_vendor(store, id);
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "OK DEL %d", id);
    return std::vector<std::string>(1, std::string(buffer));
}

std::vector<std::string> handle_review(Store &store, History &history,
                                       const std::vector<std::string> &tokens) {
    int id = 0;
    int delta = 0;
    ErrorCode code = parse_review(tokens, id, delta);
    if (code != ERR_NONE) {
        return std::vector<std::string>(1, error_text(code));
    }
    if (find_vendor(store, id) == NULL) {
        return std::vector<std::string>(1, "ERR NOTFOUND");
    }
    history_record(history, store);
    int score = review_vendor(store, id, delta);
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "OK REVIEW %d %d", id, score);
    return std::vector<std::string>(1, std::string(buffer));
}

std::vector<std::string> handle_top(Store &store,
                                    const std::vector<std::string> &tokens) {
    TopArgs args;
    ErrorCode code = parse_top(tokens, args);
    if (code != ERR_NONE) {
        return std::vector<std::string>(1, error_text(code));
    }
    std::vector<Vendor *> rows = top_vendors(store, args.limit, args.filtered, args.tier);
    std::vector<std::string> lines;
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "TOP %d", static_cast<int>(rows.size()));
    lines.push_back(std::string(buffer));
    std::vector<std::string> body = format_rows(rows);
    lines.insert(lines.end(), body.begin(), body.end());
    return lines;
}

std::vector<std::string> handle_list(Store &store,
                                     const std::vector<std::string> &tokens) {
    std::string tier;
    ErrorCode code = parse_list(tokens, tier);
    if (code != ERR_NONE) {
        return std::vector<std::string>(1, error_text(code));
    }
    std::vector<Vendor> rows = list_by_tier(store, tier);
    std::vector<std::string> lines;
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "LIST %d", static_cast<int>(rows.size()));
    lines.push_back(std::string(buffer));
    for (std::size_t index = 0; index < rows.size(); ++index) {
        lines.push_back(format_row(rows[index]));
    }
    return lines;
}

std::vector<std::string> handle_alerts(Store &store,
                                       const std::vector<std::string> &tokens) {
    ErrorCode code = parse_alerts(tokens);
    if (code != ERR_NONE) {
        return std::vector<std::string>(1, error_text(code));
    }
    std::vector<Vendor *> rows = alert_vendors(store);
    std::vector<std::string> lines;
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "ALERTS %d", static_cast<int>(rows.size()));
    lines.push_back(std::string(buffer));
    std::vector<std::string> body = format_rows(rows);
    lines.insert(lines.end(), body.begin(), body.end());
    return lines;
}

std::vector<std::string> handle_undo(Store &store, History &history,
                                     const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return std::vector<std::string>(1, "ERR SYNTAX");
    }
    if (history_undo(history, store)) {
        return std::vector<std::string>(1, "OK UNDO");
    }
    return std::vector<std::string>(1, "ERR EMPTY");
}

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens) {
    std::string command = upper_command(tokens[0]);
    if (command == "ADD") {
        return handle_add(store, history, tokens);
    }
    if (command == "UPD") {
        return handle_update(store, history, tokens);
    }
    if (command == "DEL") {
        return handle_delete(store, history, tokens);
    }
    if (command == "REVIEW") {
        return handle_review(store, history, tokens);
    }
    if (command == "TOP") {
        return handle_top(store, tokens);
    }
    if (command == "LIST") {
        return handle_list(store, tokens);
    }
    if (command == "ALERTS") {
        return handle_alerts(store, tokens);
    }
    if (command == "UNDO") {
        return handle_undo(store, history, tokens);
    }
    if (command == "REPORT") {
        if (tokens.size() != 1) {
            return std::vector<std::string>(1, "ERR SYNTAX");
        }
        return report_lines(store);
    }
    return std::vector<std::string>(1, "ERR SYNTAX");
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upper_command(tokens[0]) == "QUIT") {
            if (tokens.size() != 1) {
                std::printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        std::vector<std::string> output = dispatch(store, history, tokens);
        for (std::size_t index = 0; index < output.size(); ++index) {
            std::printf("%s\n", output[index].c_str());
        }
    }
    return 0;
}
