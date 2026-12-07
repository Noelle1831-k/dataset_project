#include "app.hpp"

#include <cctype>

static char upper_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return static_cast<char>(ch - 32);
    }
    return ch;
}

static char lower_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return static_cast<char>(ch + 32);
    }
    return ch;
}

static std::string upper_text(const std::string &text) {
    std::string result = text;
    for (size_t i = 0; i < result.size(); i += 1) {
        result[i] = upper_char(result[i]);
    }
    return result;
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    size_t position = 0;
    while (position < line.size()) {
        while (position < line.size() && std::isspace(static_cast<unsigned char>(line[position]))) {
            position += 1;
        }
        size_t start = position;
        while (position < line.size() && !std::isspace(static_cast<unsigned char>(line[position]))) {
            position += 1;
        }
        if (start < position) {
            tokens.push_back(line.substr(start, position - start));
        }
    }
    return tokens;
}

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 16) {
        return false;
    }
    char first = text[0];
    bool first_ok = (first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z');
    if (!first_ok) {
        return false;
    }
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    size_t position = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        position = 1;
    }
    if (position == text.size()) {
        return false;
    }
    long long number = 0;
    while (position < text.size()) {
        char ch = text[position];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        position += 1;
    }
    value = static_cast<int>(sign * number);
    return true;
}

bool parse_range(const std::string &text, int low, int high, int &value, std::string &error) {
    int number = 0;
    if (!parse_int(text, number)) {
        error = "ARG";
        return false;
    }
    if (number < low || number > high) {
        error = "RANGE";
        return false;
    }
    value = number;
    error.clear();
    return true;
}

bool parse_field(const std::string &text, std::string &field) {
    std::string lowered;
    for (size_t i = 0; i < text.size(); i += 1) {
        lowered.push_back(lower_char(text[i]));
    }
    if (lowered != "tier" && lowered != "enemy" && lowered != "skill" && lowered != "time") {
        return false;
    }
    field = lowered;
    return true;
}

void field_range(const std::string &field, int &low, int &high) {
    if (field == "tier") {
        low = 1;
        high = 5;
        return;
    }
    if (field == "enemy" || field == "skill") {
        low = 1;
        high = 1000;
        return;
    }
    low = 1;
    high = 300;
}

bool parse_command(const std::vector<std::string> &tokens, std::string &command) {
    if (tokens.empty()) {
        return false;
    }
    std::string name = upper_text(tokens[0]);
    int low = 0;
    int high = 0;
    if (name == "INIT") {
        high = 1;
    } else if (name == "ADD") {
        low = 5;
        high = 5;
    } else if (name == "UPDATE") {
        low = 3;
        high = 3;
    } else if (name == "DELETE") {
        low = 1;
        high = 1;
    } else if (name == "UNDO" || name == "STATS" || name == "QUIT") {
        low = 0;
        high = 0;
    } else if (name == "QUERY" || name == "LIST" || name == "TOP") {
        low = 1;
        high = 1;
    } else {
        return false;
    }
    int count = static_cast<int>(tokens.size()) - 1;
    if (count < low || count > high) {
        return false;
    }
    command = name;
    return true;
}

bool parse_tier_spec(const std::string &text, int &tier, std::string &error) {
    if (upper_text(text) == "ALL") {
        tier = 0;
        error.clear();
        return true;
    }
    return parse_range(text, 1, 5, tier, error);
}
