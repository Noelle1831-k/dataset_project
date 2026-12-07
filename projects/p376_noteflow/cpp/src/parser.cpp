#include "app.hpp"

#include <cctype>

const std::vector<std::string> TEMPLATES = {"plain", "grid", "dots"};
const std::vector<std::string> COLORS = {"red", "blue", "green", "amber", "violet"};
const std::vector<std::string> FONTS = {"sans", "serif", "mono"};
const std::vector<std::string> FIELDS = {"title", "template", "color", "font", "priority"};

void emit_error(const std::string &code) {
    std::cout << "ERR " << code << "\n";
}

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    std::string current;
    for (char ch : line) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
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

bool valid_id(const std::string &text) {
    if (text.empty() || text.size() > 24) {
        return false;
    }
    for (char ch : text) {
        if (!(std::islower(static_cast<unsigned char>(ch)) ||
              std::isdigit(static_cast<unsigned char>(ch)) || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool valid_title(const std::string &text) {
    if (text.empty() || text.size() > 32) {
        return false;
    }
    for (char ch : text) {
        if (!(std::isalnum(static_cast<unsigned char>(ch)) ||
              ch == '_' || ch == '.' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool parse_int(const std::string &text, int low, int high, int &out) {
    if (text.empty()) {
        return false;
    }
    int index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
        if (text.size() == 1) {
            return false;
        }
    }
    long long value = 0;
    while (index < static_cast<int>(text.size())) {
        char ch = text[index];
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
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
    out = static_cast<int>(value);
    return true;
}

int enum_index(const std::string &text, const std::vector<std::string> &values) {
    for (int i = 0; i < static_cast<int>(values.size()); i += 1) {
        if (text == values[i]) {
            return i;
        }
    }
    return -1;
}

int parse_depth(const std::string &text) {
    int value = 0;
    if (!parse_int(text, 0, 64, value)) {
        return -1;
    }
    return value;
}

int parse_mode(const std::string &text) {
    int value = 0;
    if (!parse_int(text, 0, 1, value)) {
        return -1;
    }
    return value;
}

bool validate_field(const std::string &field, const std::string &value,
                    int &numeric, std::string &error) {
    numeric = 0;
    error.clear();
    if (field == "title") {
        if (!valid_title(value)) {
            error = "TITLE";
            return false;
        }
        return true;
    }
    if (field == "template") {
        numeric = enum_index(value, TEMPLATES);
        if (numeric < 0) {
            error = "TEMPLATE";
            return false;
        }
        return true;
    }
    if (field == "color") {
        numeric = enum_index(value, COLORS);
        if (numeric < 0) {
            error = "COLOR";
            return false;
        }
        return true;
    }
    if (field == "font") {
        numeric = enum_index(value, FONTS);
        if (numeric < 0) {
            error = "FONT";
            return false;
        }
        return true;
    }
    if (field == "priority") {
        if (!parse_int(value, 1, 100, numeric)) {
            error = "PRIORITY";
            return false;
        }
        return true;
    }
    error = "FIELD";
    return false;
}
