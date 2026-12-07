#include "app.hpp"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int split_tokens(const std::string &line, std::string *parts, int cap) {
    int count = 0;
    size_t index = 0;
    while (index < line.size()) {
        while (index < line.size() && is_space_char(line[index])) {
            index += 1;
        }
        if (index >= line.size()) {
            break;
        }
        size_t start = index;
        while (index < line.size() && !is_space_char(line[index])) {
            index += 1;
        }
        if (count < cap) {
            parts[count] = line.substr(start, index - start);
        }
        count += 1;
    }
    return count > cap ? cap : count;
}

bool is_name_token(const std::string &text, int limit) {
    if (text.empty() || static_cast<int>(text.size()) > limit) {
        return false;
    }
    int count = 0;
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool low = ch >= 'a' && ch <= 'z';
        bool up = ch >= 'A' && ch <= 'Z';
        bool dig = ch >= '0' && ch <= '9';
        if (low || up || dig || ch == '_') {
            count += 1;
        } else {
            return false;
        }
    }
    return count > 0;
}

int digit_count(const std::string &text, int start) {
    int k = start;
    while (k < static_cast<int>(text.size())) {
        char ch = text[k];
        if (ch < '0' || ch > '9') {
            break;
        }
        k += 1;
    }
    return k - start;
}

bool parse_int(const std::string &text, long long low, long long high, long long *out) {
    if (text.empty() || text.size() > 14) {
        return false;
    }
    int start = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (start >= static_cast<int>(text.size())) {
        return false;
    }
    int digits = digit_count(text, start);
    if (digits != static_cast<int>(text.size()) - start) {
        return false;
    }
    long long value = 0;
    int index = start;
    while (index < static_cast<int>(text.size())) {
        value = value * 10 + (text[index] - '0');
        if (value > 1000000000000LL) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

const char *status_name(int index) {
    if (index == STATUS_YES) {
        return "YES";
    }
    if (index == STATUS_NO) {
        return "NO";
    }
    if (index == STATUS_MAYBE) {
        return "MAYBE";
    }
    return "PENDING";
}

int status_index(const std::string &text) {
    int index = 0;
    const char *names[4] = {"YES", "NO", "MAYBE", "PENDING"};
    while (index < 4) {
        if (text == names[index]) {
            return index;
        }
        index += 1;
    }
    return -1;
}

int parse_status(const std::string &text, bool allow_pending) {
    int index = status_index(text);
    if (index < 0) {
        return -1;
    }
    if (index == STATUS_PENDING && !allow_pending) {
        return -1;
    }
    return index;
}
