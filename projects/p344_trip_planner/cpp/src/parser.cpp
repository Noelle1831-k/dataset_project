#include "app.hpp"
#include <charconv>
#include <system_error>

std::vector<std::string> splitLine(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() &&
               (line[index] == ' ' || line[index] == '\t' ||
                line[index] == '\r' || line[index] == '\n')) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && line[index] != ' ' &&
               line[index] != '\t' && line[index] != '\r' &&
               line[index] != '\n') {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parseRange(const std::string &text, long long low, long long high,
                long long &value) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long parsed = 0;
    const char *begin = text.data() + start;
    const char *end = text.data() + text.size();
    std::from_chars_result result = std::from_chars(begin, end, parsed);
    if (result.ec != std::errc() || result.ptr != end) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    value = parsed;
    return true;
}

bool validCity(const std::string &token) {
    if (token.empty() || token.size() > 12) {
        return false;
    }
    for (std::size_t i = 0; i < token.size(); i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit) {
            return false;
        }
    }
    return true;
}

bool isMode(const std::string &mode) {
    return mode == "short" || mode == "cheap" || mode == "calm";
}

bool parseRouteArgs(const std::vector<std::string> &tokens, Route &route) {
    if (tokens.size() != 8) {
        return false;
    }
    long long rid = 0;
    if (!parseRange(tokens[1], 1, 999999, rid)) {
        return false;
    }
    if (!validCity(tokens[2]) || !validCity(tokens[3])) {
        return false;
    }
    long long distance = 0;
    long long minutes = 0;
    long long cost = 0;
    long long traffic = 0;
    if (!parseRange(tokens[4], 1, 10000, distance)) {
        return false;
    }
    if (!parseRange(tokens[5], 1, 100000, minutes)) {
        return false;
    }
    if (!parseRange(tokens[6], 0, 10000000, cost)) {
        return false;
    }
    if (!parseRange(tokens[7], 0, 100, traffic)) {
        return false;
    }
    route.rid = static_cast<int>(rid);
    route.origin = tokens[2];
    route.dest = tokens[3];
    route.distance = distance;
    route.minutes = minutes;
    route.cost = cost;
    route.traffic = traffic;
    return true;
}
