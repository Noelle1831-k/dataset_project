#include "app.hpp"

std::string trimText(const std::string &text) {
    std::size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin])) != 0) {
        begin += 1;
    }
    std::size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

std::string upperText(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        result[index] = static_cast<char>(std::toupper(static_cast<unsigned char>(result[index])));
    }
    return result;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) != 0) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        std::size_t start = index;
        while (index < line.size() && std::isspace(static_cast<unsigned char>(line[index])) == 0) {
            index += 1;
        }
        tokens.push_back(line.substr(start, index - start));
    }
    return tokens;
}

IntResult parseInteger(const std::string &text, int low, int high) {
    if (text.empty()) {
        return IntResult{false, 0, "BAD_INT"};
    }
    std::size_t index = 0;
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }
    if (index >= text.size()) {
        return IntResult{false, 0, "BAD_INT"};
    }
    std::size_t digits = 0;
    while (index < text.size()) {
        if (std::isdigit(static_cast<unsigned char>(text[index])) == 0) {
            return IntResult{false, 0, "BAD_INT"};
        }
        digits += 1;
        index += 1;
    }
    if (digits > 12) {
        return IntResult{false, 0, "RANGE"};
    }
    long long value = 0;
    try {
        value = std::stoll(text);
    } catch (const std::exception &) {
        return IntResult{false, 0, "RANGE"};
    }
    if (value < low || value > high) {
        return IntResult{false, 0, "RANGE"};
    }
    return IntResult{true, static_cast<int>(value), ""};
}

bool parseIdentifier(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    if (std::isalpha(static_cast<unsigned char>(text[0])) == 0) {
        return false;
    }
    for (std::size_t index = 1; index < text.size(); index += 1) {
        char ch = text[index];
        if (std::isalnum(static_cast<unsigned char>(ch)) == 0 && ch != '_') {
            return false;
        }
    }
    return true;
}

IntResult parseStyle(const std::string &text) {
    return parseInteger(text, 0, 2);
}

int parseScaledSpan(int size, int scale) {
    int span = (size * scale) / 100;
    return span > 0 ? span : 1;
}

bool clipInterval(int start, int span, int limit, int &lo, int &hi) {
    lo = std::max(0, start);
    hi = std::min(limit - 1, start + span - 1);
    return lo <= hi;
}
