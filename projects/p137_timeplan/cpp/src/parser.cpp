#include "app.hpp"

#include <cstddef>

std::string trimText(const std::string &text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    const std::string blanks = " \t\r\n\f\v";
    while (begin < end && blanks.find(text[begin]) != std::string::npos) {
        begin += 1;
    }
    while (end > begin && blanks.find(text[end - 1]) != std::string::npos) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string text = trimText(line);
    std::size_t index = 0;
    while (index < text.size()) {
        while (index < text.size() && (text[index] == ' ' || text[index] == '\t')) {
            index += 1;
        }
        std::size_t start = index;
        while (index < text.size() && text[index] != ' ' && text[index] != '\t') {
            index += 1;
        }
        if (start < index) {
            tokens.push_back(text.substr(start, index - start));
        }
    }
    return tokens;
}

bool parseInteger(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        sign = token[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (index == token.size()) {
        return false;
    }
    long long parsed = 0;
    while (index < token.size()) {
        char current = token[index];
        if (current < '0' || current > '9') {
            return false;
        }
        parsed = parsed * 10 + (current - '0');
        if (parsed > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    parsed *= sign;
    if (parsed < MIN_INT || parsed > MAX_INT) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool validId(int value) {
    return value >= 1 && value <= 1000000;
}

bool validMode(const std::string &mode) {
    std::string lowered;
    for (std::size_t index = 0; index < mode.size(); index += 1) {
        lowered.push_back(static_cast<char>(mode[index] >= 'A' && mode[index] <= 'Z'
            ? mode[index] + 32 : mode[index]));
    }
    return lowered == "all" || lowered == "open" || lowered == "done";
}

bool parseRange(const std::vector<std::string> &tokens, int &low, int &high) {
    if (tokens.size() == 2) {
        low = 0;
        high = MAX_INT;
        return true;
    }
    if (tokens.size() != 4) {
        return false;
    }
    if (!parseInteger(tokens[2], low) || !parseInteger(tokens[3], high)) {
        return false;
    }
    return low >= 0 && high >= low && high <= MAX_INT;
}
