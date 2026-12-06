#include "app.hpp"

static const long long MAX_AMOUNT = 100000000;

std::vector<std::string> handle_command(Store &store, History &history,
                                        const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "ADD") {
        if (tokens.size() != 5) {
            return {"ERR ARG"};
        }
        const std::string &id = tokens[1];
        const std::string &category = tokens[2];
        if (!token_ok(id) || !token_ok(category)) {
            return {"ERR SYNTAX"};
        }
        long long amount = 0;
        long long day = 0;
        if (!as_int(tokens[3], amount) || !as_int(tokens[4], day)) {
            return {"ERR SYNTAX"};
        }
        if (!in_range(amount, 0, MAX_AMOUNT) || !in_range(day, 1, 366)) {
            return {"ERR RANGE"};
        }
        std::string error = add_expense(store, history, id, category, amount, static_cast<int>(day));
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return {"OK " + std::to_string(store_count(store))};
    }
    if (command == "UPD") {
        if (tokens.size() != 4) {
            return {"ERR ARG"};
        }
        const std::string &id = tokens[1];
        const std::string &category = tokens[3];
        if (!token_ok(id) || !token_ok(category)) {
            return {"ERR SYNTAX"};
        }
        long long amount = 0;
        if (!as_int(tokens[2], amount)) {
            return {"ERR SYNTAX"};
        }
        if (!in_range(amount, 0, MAX_AMOUNT)) {
            return {"ERR RANGE"};
        }
        std::string error = update_expense(store, history, id, amount, category);
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return {"OK " + std::to_string(store_count(store))};
    }
    if (command == "DEL") {
        if (tokens.size() != 2) {
            return {"ERR ARG"};
        }
        if (!token_ok(tokens[1])) {
            return {"ERR SYNTAX"};
        }
        std::string error = delete_expense(store, history, tokens[1]);
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return {"OK " + std::to_string(store_count(store))};
    }
    if (command == "BUDGET") {
        if (tokens.size() != 3) {
            return {"ERR ARG"};
        }
        const std::string &category = tokens[1];
        if (!token_ok(category)) {
            return {"ERR SYNTAX"};
        }
        long long limit = 0;
        if (!as_int(tokens[2], limit)) {
            return {"ERR SYNTAX"};
        }
        if (!in_range(limit, 0, MAX_AMOUNT)) {
            return {"ERR RANGE"};
        }
        std::string error = set_budget(store, history, category, limit);
        if (!error.empty()) {
            return {"ERR " + error};
        }
        return {"OK BUDGET " + category + " " + std::to_string(limit)};
    }
    if (command == "TOP") {
        if (tokens.size() != 2) {
            return {"ERR ARG"};
        }
        long long k = 0;
        if (!as_int(tokens[1], k)) {
            return {"ERR SYNTAX"};
        }
        if (!in_range(k, 1, 100)) {
            return {"ERR RANGE"};
        }
        std::vector<Expense> items = top_expenses(store, k);
        std::vector<std::string> lines;
        lines.push_back("TOPLIST " + std::to_string(items.size()));
        long long index = 1;
        for (const Expense &item : items) {
            lines.push_back("TOP " + std::to_string(index) + " " + item.id + " " +
                            std::to_string(item.amount) + " " + item.cat + " " +
                            std::to_string(item.day));
            index += 1;
        }
        return lines;
    }
    if (command == "RANGE") {
        if (tokens.size() != 3) {
            return {"ERR ARG"};
        }
        long long low = 0;
        long long high = 0;
        if (!as_int(tokens[1], low) || !as_int(tokens[2], high)) {
            return {"ERR SYNTAX"};
        }
        if (!in_range(low, 0, 366) || !in_range(high, 0, 366)) {
            return {"ERR RANGE"};
        }
        if (low > high) {
            return {"ERR RANGE"};
        }
        std::vector<Expense> items = range_scan(store, static_cast<int>(low), static_cast<int>(high));
        std::vector<std::string> lines;
        lines.push_back("RANGE " + std::to_string(items.size()));
        for (const Expense &item : items) {
            lines.push_back("ROW " + item.id + " " + item.cat + " " + std::to_string(item.amount) +
                            " " + std::to_string(item.day));
        }
        return lines;
    }
    if (command == "REPORT") {
        if (tokens.size() != 2) {
            return {"ERR ARG"};
        }
        if (!token_ok(tokens[1])) {
            return {"ERR SYNTAX"};
        }
        CategoryReport report = category_report(store, tokens[1]);
        return {format_report(tokens[1], report)};
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        return {overall_stats(store)};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        std::string kind = undo_last(store, history);
        if (kind.empty()) {
            return {"ERR EMPTY_HISTORY"};
        }
        return {"OK UNDO " + kind};
    }
    return {"ERR UNKNOWN"};
}

int main(void) {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parse_line(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> output = handle_command(store, history, tokens);
        for (const std::string &row : output) {
            std::cout << row << '\n';
        }
    }
    return 0;
}
