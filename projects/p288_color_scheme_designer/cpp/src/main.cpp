#include "app.hpp"

static const char *ERR_SYNTAX = "ERR SYNTAX";
static const char *ERR_ARG = "ERR ARG";
static const char *ERR_RANGE = "ERR RANGE";
static const char *ERR_UNKNOWN = "ERR UNKNOWN";

static std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens) {
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    std::string command = tokens[0];
    for (size_t i = 0; i < command.size(); ++i) {
        command[i] = static_cast<char>(::toupper(command[i]));
    }
    if (command == "ADD") {
        return addItem(store, args);
    }
    if (command == "SET") {
        return setItem(store, args);
    }
    if (command == "DEL") {
        return delItem(store, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return std::vector<std::string>(1, std::string(ERR_SYNTAX));
        }
        return undo(store);
    }
    if (command == "QUERY") {
        if (args.size() < 2 || args.size() > 3) {
            return std::vector<std::string>(1, std::string(ERR_SYNTAX));
        }
        long long low = 0;
        long long high = 0;
        bool okLow = parseIntStrict(args[0], low);
        bool okHigh = parseIntStrict(args[1], high);
        long long minSat = 0;
        if (args.size() == 3 && !parseIntStrict(args[2], minSat)) {
            return std::vector<std::string>(1, std::string(ERR_ARG));
        }
        int outLow = 0;
        int outHigh = 0;
        int outSat = 0;
        bool bounds = okLow && okHigh &&
            validateRange(low, high, minSat, outLow, outHigh, outSat);
        if (!bounds) {
            if (!okLow || !okHigh) {
                return std::vector<std::string>(1, std::string(ERR_ARG));
            }
            return std::vector<std::string>(1, std::string(ERR_RANGE));
        }
        return runQuery(store, outLow, outHigh, outSat);
    }
    if (command == "RANK") {
        if (args.size() != 1) {
            return std::vector<std::string>(1, std::string(ERR_SYNTAX));
        }
        long long probe = 0;
        bool numeric = parseIntStrict(args[0], probe);
        int limit = 0;
        bool valid = validateLimit(args[0], limit);
        if (!numeric) {
            return std::vector<std::string>(1, std::string(ERR_ARG));
        }
        if (!valid) {
            return std::vector<std::string>(1, std::string(ERR_RANGE));
        }
        return rankItems(store, limit);
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return std::vector<std::string>(1, std::string(ERR_SYNTAX));
        }
        return collectStats(store);
    }
    return std::vector<std::string>(1, std::string(ERR_UNKNOWN));
}

int main(void) {
    std::ios::sync_with_stdio(false);
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        std::string head = tokens[0];
        for (size_t i = 0; i < head.size(); ++i) {
            head[i] = static_cast<char>(::toupper(head[i]));
        }
        if (head == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(store, tokens);
        for (size_t i = 0; i < out.size(); ++i) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
