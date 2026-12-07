#include "app.hpp"

std::string trim_line(const std::string &text) {
    int begin = 0;
    int end = static_cast<int>(text.size());
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin]))) {
        begin += 1;
    }
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        end -= 1;
    }
    return text.substr(begin, end - begin);
}

bool is_blank(const std::string &line) {
    return line.size() == 0;
}

std::vector<std::string> split_tokens(const std::string &line) {
    std::vector<std::string> out;
    int index = 0;
    int length = static_cast<int>(line.size());
    while (index < length) {
        while (index < length && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        int start = index;
        while (index < length && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        out.push_back(line.substr(start, index - start));
    }
    return out;
}

std::vector<std::string> split_head(const std::string &line, int count) {
    std::vector<std::string> out;
    int index = 0;
    int length = static_cast<int>(line.size());
    while (static_cast<int>(out.size()) < count - 1) {
        while (index < length && std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        if (index >= length) {
            return std::vector<std::string>();
        }
        int start = index;
        while (index < length && !std::isspace(static_cast<unsigned char>(line[index]))) {
            index += 1;
        }
        out.push_back(line.substr(start, index - start));
    }
    while (index < length && std::isspace(static_cast<unsigned char>(line[index]))) {
        index += 1;
    }
    if (index >= length) {
        return std::vector<std::string>();
    }
    out.push_back(line.substr(index));
    return out;
}

bool parse_int(const std::string &token, int &out) {
    if (token.empty()) {
        return false;
    }
    int index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        sign = token[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (index >= static_cast<int>(token.size())) {
        return false;
    }
    long long value = 0;
    while (index < static_cast<int>(token.size())) {
        char ch = token[index];
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return false;
        }
        index += 1;
    }
    out = static_cast<int>(value) * sign;
    return true;
}

bool parse_name(const std::string &token, std::string &out) {
    if (token.empty() || static_cast<int>(token.size()) > MAX_NAME) {
        return false;
    }
    for (int index = 0; index < static_cast<int>(token.size()); index += 1) {
        char ch = token[index];
        if (!(std::isalnum(static_cast<unsigned char>(ch)) || ch == '_')) {
            return false;
        }
    }
    out = token;
    return true;
}

bool parse_style_token(const std::string &token, std::string &out) {
    if (token.empty() || static_cast<int>(token.size()) > MAX_NAME) {
        return false;
    }
    for (int index = 0; index < static_cast<int>(token.size()); index += 1) {
        char ch = token[index];
        if (!(std::isalnum(static_cast<unsigned char>(ch)) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    out = token;
    return true;
}

bool parse_range(const std::string &a, const std::string &b, int limit,
                 int &start, int &end) {
    int low = 0;
    int high = 0;
    if (!parse_int(a, low) || !parse_int(b, high)) {
        return false;
    }
    if (low < 0 || high <= low || high > limit) {
        return false;
    }
    start = low;
    end = high;
    return true;
}

bool parse_duration(const std::string &token, int &out) {
    int value = 0;
    if (!parse_int(token, value)) {
        return false;
    }
    if (value <= 0 || value > MAX_DURATION) {
        return false;
    }
    out = value;
    return true;
}

bool clean_text(const std::string &raw, std::string &out) {
    std::string text;
    int index = 0;
    int length = static_cast<int>(raw.size());
    while (index < length) {
        while (index < length && std::isspace(static_cast<unsigned char>(raw[index]))) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (!text.empty()) {
            text.push_back(' ');
        }
        while (index < length && !std::isspace(static_cast<unsigned char>(raw[index]))) {
            text.push_back(raw[index]);
            index += 1;
        }
    }
    if (text.empty() || static_cast<int>(text.size()) > MAX_TEXT) {
        return false;
    }
    out = text;
    return true;
}
