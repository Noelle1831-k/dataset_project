#include "app.hpp"

std::vector<std::string> splitFields(const std::string &line) {
    std::istringstream stream(line);
    std::vector<std::string> fields;
    std::string token;
    while (stream >> token) {
        fields.push_back(token);
    }
    return fields;
}

bool parseInteger(const std::string &token, long long low, long long high,
                  long long &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    bool negative = false;
    if (token[index] == '+' || token[index] == '-') {
        negative = token[index] == '-';
        index += 1;
    }
    if (index == token.size()) {
        return false;
    }
    unsigned long long magnitude = 0;
    while (index < token.size()) {
        if (!std::isdigit(static_cast<unsigned char>(token[index]))) {
            return false;
        }
        magnitude = magnitude * 10ULL + static_cast<unsigned long long>(token[index] - '0');
        if (magnitude > 1000000000000ULL) {
            return false;
        }
        index += 1;
    }
    long long parsed = negative ? -static_cast<long long>(magnitude)
                                : static_cast<long long>(magnitude);
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool validId(const std::string &token) {
    if (token.size() < 1 || token.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < token.size(); index += 1) {
        unsigned char ch = static_cast<unsigned char>(token[index]);
        if (!std::isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool validLabel(const std::string &token) {
    return token.size() >= 1 && token.size() <= 40;
}

ParsedItem parseElement(const std::vector<std::string> &args) {
    ParsedItem result;
    result.ok = false;
    if (args.size() != 7) {
        result.error = "SYNTAX";
        return result;
    }
    if (!validId(args[0])) {
        result.error = "ARG";
        return result;
    }
    long long low[5] = {-10000, -10000, 1, 1, 0};
    long long high[5] = {10000, 10000, 10000, 10000, 999};
    long long values[5];
    for (int index = 0; index < 5; index += 1) {
        if (!parseInteger(args[static_cast<std::size_t>(index + 1)],
                          low[index], high[index], values[index])) {
            result.error = "ARG";
            return result;
        }
    }
    if (!validLabel(args[6])) {
        result.error = "ARG";
        return result;
    }
    result.item.id = args[0];
    result.item.x = values[0];
    result.item.y = values[1];
    result.item.w = values[2];
    result.item.h = values[3];
    result.item.layer = values[4];
    result.item.label = args[6];
    result.ok = true;
    return result;
}

ParsedValue parseLayer(const std::vector<std::string> &args) {
    ParsedValue result;
    result.ok = false;
    if (args.empty() || (args.size() == 1 && args[0] == "*")) {
        result.ok = true;
        result.value = -1;
        return result;
    }
    if (args.size() != 1) {
        result.error = "SYNTAX";
        return result;
    }
    long long value = 0;
    if (!parseInteger(args[0], 0, 999, value)) {
        result.error = "ARG";
        return result;
    }
    result.ok = true;
    result.value = value;
    return result;
}

ParsedValue parseRank(const std::vector<std::string> &args) {
    ParsedValue result;
    result.ok = false;
    if (args.size() != 1) {
        result.error = "SYNTAX";
        return result;
    }
    long long value = 0;
    if (!parseInteger(args[0], 1, 100000, value)) {
        result.error = "ARG";
        return result;
    }
    result.ok = true;
    result.value = value;
    return result;
}
