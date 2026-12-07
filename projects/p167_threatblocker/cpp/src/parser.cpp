#include "app.hpp"

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

bool parse_int(const std::string &text, long long &out) {
    if (text.empty()) {
        return false;
    }
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= text.size()) {
        return false;
    }
    long long value = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        value = value * 10 + (text[index] - '0');
        if (value > 1000000000000000000LL) {
            return false;
        }
    }
    if (text[0] == '-') {
        value = -value;
    }
    out = value;
    return true;
}

bool parse_uint(const std::string &text, int &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < 0 || value > 2147483647LL) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_positive(const std::string &text, int &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value <= 0 || value > 2147483647LL) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_name(const std::string &text, std::string &out) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        char ch = text[index];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-' || ch == '.';
        if (!ok) {
            return false;
        }
    }
    out = text;
    return true;
}

bool in_range(const std::string &text, int low, int high, int &out) {
    long long value = 0;
    if (!parse_int(text, value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

bool parse_payload(const std::string &text, std::vector<std::pair<int, int> > &out) {
    if (text.empty()) {
        return false;
    }
    std::vector<std::string> segments;
    std::size_t start = 0;
    while (start <= text.size()) {
        std::size_t comma = text.find(',', start);
        if (comma == std::string::npos) {
            segments.push_back(text.substr(start));
            break;
        }
        segments.push_back(text.substr(start, comma - start));
        start = comma + 1;
    }
    if (segments.size() < 1 || segments.size() > 8) {
        return false;
    }
    out.clear();
    for (std::size_t index = 0; index < segments.size(); index += 1) {
        std::size_t colon = segments[index].find(':');
        if (colon == std::string::npos) {
            return false;
        }
        std::string left = segments[index].substr(0, colon);
        std::string right = segments[index].substr(colon + 1);
        if (left.find(':') != std::string::npos || right.find(':') != std::string::npos) {
            return false;
        }
        int cat = 0;
        int hits = 0;
        if (!in_range(left, 1, 5, cat)) {
            return false;
        }
        if (!parse_uint(right, hits)) {
            return false;
        }
        out.push_back(std::make_pair(cat, hits));
    }
    return true;
}
