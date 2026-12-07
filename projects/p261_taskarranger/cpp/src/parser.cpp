#include "app.hpp"

#include <sstream>

namespace {

bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_alpha_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

}  // namespace

const std::vector<std::string> &categories() {
    static const std::vector<std::string> names = {"WORK", "PERSONAL", "STUDY", "HOME"};
    return names;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::istringstream stream(line);
    std::string token;
    while (stream >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

bool parse_int(const std::string &token, int &value) {
    if (token.empty()) {
        return false;
    }
    std::size_t at = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        at = 1;
    }
    std::size_t digits = token.size() - at;
    if (digits == 0 || digits > 7) {
        return false;
    }
    int parsed = 0;
    for (; at < token.size(); at += 1) {
        char ch = token[at];
        if (!is_digit_char(ch)) {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
    }
    value = sign * parsed;
    return true;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > static_cast<std::size_t>(kMaxId)) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (is_alpha_char(ch) || is_digit_char(ch) || ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_title(const std::string &text) {
    if (text.empty() || text.size() > static_cast<std::size_t>(kMaxTitle)) {
        return false;
    }
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (is_alpha_char(ch) || is_digit_char(ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_category(const std::string &text) {
    const std::vector<std::string> &names = categories();
    for (std::size_t i = 0; i < names.size(); i += 1) {
        if (names[i] == text) {
            return true;
        }
    }
    return false;
}

bool valid_priority(int value) {
    return value >= 1 && value <= kMaxPriority;
}

bool valid_duration(int value) {
    if (value < kSlotStep || value > kMaxDuration) {
        return false;
    }
    return value % kSlotStep == 0;
}

bool valid_start(int value) {
    if (value == -1) {
        return true;
    }
    if (value < 0 || value > kDayMinutes) {
        return false;
    }
    return value % kSlotStep == 0;
}

bool valid_span(int start, int duration) {
    if (start == -1) {
        return true;
    }
    return start + duration <= kDayMinutes;
}
