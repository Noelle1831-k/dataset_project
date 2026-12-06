#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (std::size_t index = 0; index < line.size(); index += 1) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        } else {
            current.push_back(ch);
        }
    }
    if (!current.empty()) {
        tokens.push_back(current);
    }
    return tokens;
}

std::string normalize_word(const std::string &text) {
    std::string result = text;
    for (std::size_t index = 0; index < result.size(); index += 1) {
        char ch = result[index];
        if (ch >= 'a' && ch <= 'z') {
            result[index] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return result;
}

bool parse_integer(const std::string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    bool negative = false;
    std::size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start == text.size()) {
        return false;
    }
    long long magnitude = 0;
    for (std::size_t index = start; index < text.size(); index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 1000000000LL) {
            return false;
        }
    }
    value = static_cast<int>(negative ? -magnitude : magnitude);
    return true;
}

int type_index(const std::string &name) {
    std::string upper = normalize_word(name);
    const char *names[5] = {"HAB", "MINE", "SOLAR", "FARM", "LAB"};
    for (int index = 0; index < 5; index += 1) {
        if (upper == names[index]) {
            return index;
        }
    }
    return -1;
}

std::string type_name(int type_id) {
    const char *names[5] = {"HAB", "MINE", "SOLAR", "FARM", "LAB"};
    if (type_id < 0 || type_id >= 5) {
        return "NONE";
    }
    return names[type_id];
}

bool is_planet(const std::string &name) {
    std::string upper = normalize_word(name);
    return upper == "TERRA" || upper == "MARS" || upper == "EUROPA";
}
