#include "app.hpp"

static bool all_digits(const std::string &text, std::size_t start) {
    if (start >= text.size()) {
        return false;
    }
    for (std::size_t index = start; index < text.size(); index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
    }
    return true;
}

int parse_int(const std::string &text, int low, int high) {
    std::size_t start = 0;
    if (!text.empty() && (text[0] == '+' || text[0] == '-')) {
        start = 1;
    }
    if (!all_digits(text, start)) {
        throw ParseError("ARG");
    }
    long long value = 0;
    try {
        value = std::stoll(text);
    } catch (const std::exception &) {
        throw ParseError("RANGE");
    }
    std::string canonical = std::to_string(value);
    bool same = canonical == text;
    if (!same && text.size() > 0 && text[0] == '+') {
        same = canonical == text.substr(1);
    }
    if (!same) {
        throw ParseError("ARG");
    }
    if (value < low || value > high) {
        throw ParseError("RANGE");
    }
    return static_cast<int>(value);
}

std::string parse_word(const std::string &text) {
    if (text.empty() || text.size() > 40) {
        throw ParseError("ARG");
    }
    for (std::size_t index = 0; index < text.size(); index += 1) {
        unsigned char ch = static_cast<unsigned char>(text[index]);
        if (!(std::isalnum(ch) || ch == '_' || ch == '-')) {
            throw ParseError("ARG");
        }
    }
    return text;
}

static std::string trim_token(const std::string &text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin]))) {
        begin += 1;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> parse_csv(const std::string &text) {
    if (text.empty()) {
        throw ParseError("EMPTY");
    }
    std::vector<std::string> pieces;
    std::size_t start = 0;
    while (start <= text.size()) {
        std::size_t comma = text.find(',', start);
        if (comma == std::string::npos) {
            pieces.push_back(text.substr(start));
            break;
        }
        pieces.push_back(text.substr(start, comma - start));
        start = comma + 1;
    }
    if (pieces.size() > 16) {
        throw ParseError("RANGE");
    }
    std::vector<std::string> values;
    for (std::size_t index = 0; index < pieces.size(); index += 1) {
        std::string token = parse_word(trim_token(pieces[index]));
        std::transform(token.begin(), token.end(), token.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        bool seen = false;
        for (std::size_t prior = 0; prior < values.size(); prior += 1) {
            if (values[prior] == token) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            values.push_back(token);
        }
    }
    if (values.empty()) {
        throw ParseError("EMPTY");
    }
    return values;
}

int parse_severity(const std::string &text) {
    return parse_int(text, 1, 5);
}

int parse_cost(const std::string &text) {
    return parse_int(text, 0, 1000000);
}

std::string parse_case_id(const std::string &text) {
    return parse_word(text);
}
