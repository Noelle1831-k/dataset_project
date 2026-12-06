#include <cctype>

#include "app.hpp"

std::vector<std::string> tokenize(const std::string &line) {
    std::vector<std::string> tokens;
    int index = 0;
    int size = static_cast<int>(line.size());
    while (index < size) {
        while (index < size && std::isspace(static_cast<unsigned char>(line[index])) != 0) {
            index += 1;
        }
        if (index >= size) {
            break;
        }
        int start = index;
        while (index < size && std::isspace(static_cast<unsigned char>(line[index])) == 0) {
            index += 1;
        }
        tokens.push_back(line.substr(static_cast<size_t>(start),
                                     static_cast<size_t>(index - start)));
    }
    return tokens;
}

bool parse_uint(const std::string &token, int &out) {
    if (token.empty() || token.size() > 6) {
        return false;
    }
    int total = 0;
    for (size_t index = 0; index < token.size(); index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
    }
    out = total;
    return true;
}

bool is_word(const std::string &token, int limit) {
    int size = static_cast<int>(token.size());
    if (size < 1 || size > limit) {
        return false;
    }
    for (int index = 0; index < size; index += 1) {
        char ch = token[static_cast<size_t>(index)];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        bool underscore = ch == '_';
        if (!digit && !upper && !lower && !underscore) {
            return false;
        }
    }
    return true;
}

bool is_field(const std::string &name) {
    static const char *fields[] = {"name", "family", "tier", "hp", "atk", "def", "reward", "weakness"};
    for (int index = 0; index < 8; index += 1) {
        if (name == fields[index]) {
            return true;
        }
    }
    return false;
}

bool is_sort_mode(const std::string &mode) {
    static const char *modes[] = {"threat", "reward", "tier", "name", "id"};
    for (int index = 0; index < 5; index += 1) {
        if (mode == modes[index]) {
            return true;
        }
    }
    return false;
}

void field_bounds(const std::string &field, int &low, int &high) {
    if (field == "tier") {
        low = 1;
        high = 10;
        return;
    }
    if (field == "hp") {
        low = 1;
        high = 99999;
        return;
    }
    if (field == "atk" || field == "def" || field == "reward") {
        low = 0;
        high = 9999;
        return;
    }
    low = 0;
    high = 0;
}

int field_word_limit(const std::string &field) {
    if (field == "name") {
        return MON_NAME_MAX;
    }
    if (field == "family") {
        return FAMILY_MAX;
    }
    if (field == "weakness") {
        return WEAK_MAX;
    }
    return 0;
}

std::string to_upper(const std::string &text) {
    std::string out = text;
    for (size_t index = 0; index < out.size(); index += 1) {
        char ch = out[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = static_cast<char>(ch - 'a' + 'A');
        }
    }
    return out;
}
