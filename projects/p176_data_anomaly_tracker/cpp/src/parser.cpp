#include "app.hpp"
#include <sstream>

long long parse_int(const std::string &text, bool *ok) {
    *ok = false;
    if (text.empty()) {
        return 0;
    }
    std::size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == text.size()) {
        return 0;
    }
    for (std::size_t i = start; i < text.size(); i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
    }
    char *end = nullptr;
    long long value = std::strtoll(text.c_str(), &end, 10);
    if (end == nullptr || end[0] != '\0') {
        return 0;
    }
    if (value < -1000000000LL || value > 1000000000LL) {
        return 0;
    }
    *ok = true;
    return value;
}

bool valid_id(const std::string &text) {
    if (text.size() < 1 || text.size() > 20) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char c = text[i];
        bool digit = c >= '0' && c <= '9';
        bool upper = c >= 'A' && c <= 'Z';
        bool lower = c >= 'a' && c <= 'z';
        if (!(digit || upper || lower || c == '_')) {
            return false;
        }
    }
    return true;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> parts;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        parts.push_back(token);
    }
    return parts;
}

bool parse_bounds(const std::vector<std::string> &parts, std::size_t index,
                  long long *low, long long *high) {
    if (parts.size() != index + 2) {
        return false;
    }
    bool ok_low = false;
    bool ok_high = false;
    long long first = parse_int(parts[index], &ok_low);
    long long second = parse_int(parts[index + 1], &ok_high);
    if (!ok_low || !ok_high) {
        return false;
    }
    if (first < 0 || second > 1000000000LL || first > second) {
        return false;
    }
    *low = first;
    *high = second;
    return true;
}
